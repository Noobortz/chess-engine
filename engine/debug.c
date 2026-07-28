#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "debug.h"
#include "game.h"
#include "bit_funcs.h"
#include "notation.h"
#include "search.h"
#include "perft.h"

static bool readPerftTest(FILE *fp, PerftTest *test);
//static bool readSearchTest(FILE *fp, SearchTest *test);

void printBoard(const Board *b) {
    for (int rank = 7; rank >= 0; rank--) {
        printf("%d  ", rank + 1);
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            printf("%c ", pieceToASCII(b->board[sq]));
        }
        putchar('\n');
    }
    putchar('\n');
    printf("   a b c d e f g h");
    putchar('\n');
    putchar('\n');
}


void printBitboard(Bitboard bb) {
    for (int rank = 7; rank >= 0; rank--) {
        printf("%d  ", rank + 1);
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            printf("%c ", (getBit(bb, sq)) ? '1' : '.');
        }
        putchar('\n');
    }
    putchar('\n');
    printf("   a b c d e f g h");
    putchar('\n');
    putchar('\n');
}


void printAllBitboards(const Game *g) {
    printf("PIECES: \n");

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            printf("%c: \n", pieceToASCII((Piece){j, i}));
            printBitboard(g->board.bitboards[i][j]);
        }
    }

    printf("OCCUPANCIES: \n");
    printf("WHITE: \n");
    printBitboard(g->board.occupancies[WHITE]);

    printf("BLACK: \n");
    printBitboard(g->board.occupancies[BLACK]);

    printf("BOTH: \n");
    printBitboard(g->board.occupancies[BOTH]);
}


void printGameState(const Game *g) {
    printf("%c ", (g->turn == WHITE) ? 'w' : 'b');
    
    if (g->castling == CASTLE_NONE) {
        printf("- ");
    } else {
        if (g->castling & CASTLE_WK) {
            printf("K");
        }

        if (g->castling & CASTLE_WQ) {
            printf("Q");
        }

        if (g->castling & CASTLE_BK) {
            printf("k");
        }

        if (g->castling & CASTLE_BQ) {
            printf("q");
        }

        putchar(' ');
    }

    printf("%s ", squareToASCII[g->enPassantSq]);
    printf("%d ", g->halfmove);
    printf("%d\n", g->fullmove);
    putchar('\n');
}


void printMove(const Move *m) {
    printf("%c, %s, %s, %c, %c, %d\n", 
        pieceToASCII(m->piece), 
        squareToASCII[m->from], 
        squareToASCII[m->to], 
        pieceToASCII(m->captured), 
        pieceToASCII(m->promotion), 
        m->flags
    );
}


void printMoveList(const Move *moveList, int moveCount) {
    for (int i = 0; i < moveCount; i++) {
        Move m = moveList[i];

        printf("%d. %c%s ", i + 1, pieceToASCII(m.piece), squareToASCII[m.to]);

        if (!isNoPiece(m.captured)) {
            printf("%c ", pieceToASCII(m.captured));
        }

        if (m.flags == FLAG_PROMOTION) {
            printf("%c ", pieceToASCII(m.promotion));
        }

        putchar('\n');
    }
    putchar('\n');
}


void printMoveListSAN(Game *g, const Move *moveList, int moveCount) {
    char SAN[MAX_SAN_LENGTH];

    for (int i = 0; i < moveCount; i++) {
        strcpy(SAN, "");

        moveToSAN(g, moveList[i], SAN);
        printf("%d. %s\n", i + 1, SAN);
    }
}


void printSearch(Game *g, int depth) {
    SearchContext search = {0};

    BestMove best = searchBestMove(g, depth, &search);

    printf("Depth: %d\n", depth);

    printf("Best move: ");
    printMove(&best.move);

    printf("Score: %d\n", best.score);
    
    printf("Nodes: %lld\n", search.nodes);
    printf("Elapsed time: %.3f s\n", search.elapsedTime);
    printf("NPS: %.2f N/s\n", (double)search.nodes / search.elapsedTime);
}


void perftTest(void) {
    FILE *fp = fopen(PROJECT_ROOT "/positions/perft_test.txt", "r");

    if (fp == NULL) {
        return;
    }

    //--------------------------------------------------

    Game g;
    PerftTest currTest;
    int success = 1;

    while (readPerftTest(fp, &currTest)) {
        clearGame(&g);
        loadFEN(&g, currTest.position);

        uint64_t result = perft(&g, currTest.depth);
        uint64_t expected = currTest.expected;

        if (result == expected) {
            printf(" %s", "[" "\x1B[32m" "HIT" "\x1B[0m" "]");
        } else {
            printf("%s", "[" "\x1B[31m" "MISS" "\x1B[0m" "]");
            success = 0;
        }
        
        putchar(' ');
        printf("Expected: %-10llu", expected);
        printf("Result: %llu\n", result);
    }

    putchar('\n');
    printf("Final Result: %s\n", (success) ? "\x1B[32m" " SUCCESS" "\x1B[0m" : "\x1B[31m" " FAILURE" "\x1B[0m");

    //--------------------------------------------------

    fclose(fp);
}


static bool readPerftTest(FILE *fp, PerftTest *test) {
    char content[MAX_FEN_LENGTH];

    if (fgets(content, sizeof(content), fp) == NULL) {return 0;}
    cleanString(content);
    strcpy(test->position, content); // read position

    if (fgets(content, sizeof(content), fp) == NULL) {return 0;}
    cleanString(content);
    test->depth = (int)strtol(content, NULL, 10); // read depth

    if (fgets(content, sizeof(content), fp) == NULL) {return 0;}
    cleanString(content);
    test->expected = strtoull(content, NULL, 10); // read expected

    fgets(content, sizeof(content), fp); // consume blank line

    return 1;
}


/*static void searchTest(int depth) {
    FILE *fp = fopen(PROJECT_ROOT "/positions/search_test.txt", "r");

    if (fp == NULL) {
        return;
    }

    Game *g;
    SearchTest currTest;

    while (readSearchTest(fp, &currTest)) {
        clearGame(g);
        loadGame(g, currTest.position);

        BestMove best = searchBestMove(g, depth, NULL);
    }

    fclose(fp);
}


bool readSearchTest(FILE *fp, SearchTest *test) {

}*/