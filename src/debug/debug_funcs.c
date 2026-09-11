#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "debug/debug_funcs.h"
#include "position/game.h"
#include "util/bit_funcs.h"
#include "io/notation.h"
#include "position/types.h"

// -----------------------------------------------

void printBoard(const Board *b, PieceColor orientation) {
    for (int rank = 7; rank >= 0; rank--) {
        int orient_rank = (orientation == WHITE) ? rank : 7 - rank;

        printf("%d  ", orient_rank + 1);
        for (int file = 0; file < 8; file++) {
            int orient_file = (orientation == WHITE) ? file : 7 - file;

            Square sq = getSq(orient_file, orient_rank);
            printf("%c ", pieceToASCII(getPiece(b, sq)));
        }
        putchar('\n');
    }

    putchar('\n');
    
    if (orientation == WHITE) {
        printf("   a b c d e f g h");
    } 
    
    else if (orientation == BLACK){
        printf("   h g f e d c b a");
    }
    
    putchar('\n');
}


void printBitboard(Bitboard bb) {
    for (int rank = 7; rank >= 0; rank--) {
        printf("%d  ", rank + 1);
        for (int file = 0; file < 8; file++) {
            Square sq = getSq(file, rank);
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
            printf("%c: \n", pieceToASCII((Piece){i, j}));
            printBitboard(g->board.Bitboards[i][j]);
        }
    }

    printf("OCCUPANCIES: \n");
    printf("WHITE: \n");
    printBitboard(g->board.Occupancies[WHITE]);

    printf("BLACK: \n");
    printBitboard(g->board.Occupancies[BLACK]);

    printf("BOTH: \n");
    printBitboard(g->board.Occupancies[BOTH]);
}


void printGameState(const Game *g) {
    printf("%c ", (g->sideToMove == WHITE) ? 'w' : 'b');
    
    if (g->castleRights == NO_CASTLE) {
        printf("- ");
    } else {
        if (g->castleRights & CASTLE_WK) {
            printf("K");
        }

        if (g->castleRights & CASTLE_WQ) {
            printf("Q");
        }

        if (g->castleRights & CASTLE_BK) {
            printf("k");
        }

        if (g->castleRights & CASTLE_BQ) {
            printf("q");
        }

        putchar(' ');
    }

    printf("%s ", SquareToASCII[g->enPassantSq]);
    printf("%d ", g->halfmoveClock);
    printf("%d\n", g->fullmoveNumber);
    putchar('\n');
}


void printMove(Move m) {
    printf("%c, %s, %s, %c, %c, %d\n", 
        pieceToASCII(m.piece), 
        SquareToASCII[m.from], 
        SquareToASCII[m.to], 
        pieceToASCII(m.captured), 
        pieceToASCII(m.promotion), 
        m.flags
    );
}


void printMoveList(const Move *moveList, int moveCount) {
    for (int i = 0; i < moveCount; i++) {
        Move m = moveList[i];

        printf("%d. %c%s ", i + 1, pieceToASCII(m.piece), SquareToASCII[m.to]);

        if (m.flags & FLAG_CAPTURE) {
            printf("%c ", pieceToASCII(m.captured));
        }

        if (m.flags & FLAG_PROMOTION) {
            printf("%c ", pieceToASCII(m.promotion));
        }

        putchar('\n');
    }
    putchar('\n');
}


void printMoveSAN(Game *g, Move m) {
    char SAN[MAX_SAN_LENGTH];

    strcpy(SAN, "");
    moveToSAN(g, m, SAN);

    printf("%s\n", SAN);
    putchar('\n');
}


void printMoveListSAN(Game *g, const Move *moveList, int moveCount) {
    char SAN[MAX_SAN_LENGTH];

    for (int i = 0; i < moveCount; i++) {
        strcpy(SAN, "");

        moveToSAN(g, moveList[i], SAN);
        printf("%d. %s\n", i + 1, SAN);
    }
    putchar('\n');
}