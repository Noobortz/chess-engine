#include <stdio.h>
#include <stdbool.h>
#include "debug.h"
#include "game.h"
#include "bit_funcs.h"
#include "notation.h"
#include "search.h"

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