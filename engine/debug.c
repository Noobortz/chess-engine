#include <stdio.h>
#include <stdbool.h>
#include "debug.h"
#include "game.h"
#include "bitboard.h"
#include "attack.h"
#include "attack_bb.h"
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


void printIsAttacked(const Game *g, Square sq, Color bySide) {
    bool isAttacked = isSquareAttackedBB(g, sq, bySide);
    printf("%s is %s by %s\n", squareToASCII[sq], (isAttacked) ? "attacked" : "not attacked", (bySide == WHITE) ? "White" : "Black");
}


void printInCheck(const Game *g, Color side) {
    bool isInCheck = inCheckBB(g, side);
    printf("%s %s in check\n", (side == WHITE) ? "White King" : "Black King", (isInCheck) ? "is" : "is not");
}