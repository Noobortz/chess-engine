#include <stdio.h>
#include <stdbool.h>
#include "debug.h"
#include "game.h"
#include "bitboard.h"
#include "notation.h"

void printBoard(const Board *b) {
    for (int rank = 7; rank >= 0; rank--) {
        printf("%d  ", rank + 1);
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            printf("%c ", pieceToASCII[b->board[sq]]);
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

    for (int i = 0; i < 12; i++) {
        printf("%c: \n", pieceToASCII[i + 1]);
        printBitboard(g->board.bitboards[i]);
    }

    printf("OCCUPANCIES: \n");
    printf("WHITE: \n");
    printBitboard(g->board.occupancies[WHITE]);

    printf("BLACK: \n");
    printBitboard(g->board.occupancies[BLACK]);

    printf("BOTH: \n");
    printBitboard(g->board.occupancies[BOTH]);
}


void printState(const Game *g) {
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
        pieceToASCII[m->piece], 
        squareToASCII[m->from], 
        squareToASCII[m->to], 
        pieceToASCII[m->captured], 
        pieceToASCII[m->promotion], 
        m->flags
    );
}


void printMoveList(const Move *moveList, int moveCount) {
    for (int i = 0; i < moveCount; i++) {
        Move m = moveList[i];

        printf("%d. %c%s ", i + 1, pieceToASCII[m.piece], squareToASCII[m.to]);

        if (m.captured != EMPTY) {
            printf("%c ", pieceToASCII[m.captured]);
        }

        if (m.flags == FLAG_PROMOTION) {
            printf("%c ", pieceToASCII[m.promotion]);
        }

        putchar('\n');
    }
    putchar('\n');
}