#ifndef DEBUG_FUNCS_H
#define DEBUG_FUNCS_H

#include <stdio.h>
#include "position/game.h"
#include "movegen/attack.h"
#include "io/notation.h"
#include "io/fen.h"
#include "movegen/move_gen.h"

#define MAX_STR_LENGTH 256

// Board Debug
void printBoard(const Board *b);
void printBitboard(Bitboard bb);
void printAllBitboards(const Game *g);

// Game Debug
void printGameState(const Game *g);

// Move Debug
void printMove(const Move *m);
void printMoveList(const Move *moveList, int moveCount);
void printMoveListSAN(Game *g, const Move *moveList, int moveCount);

// Search Debug
void searchTest(int depth);
void printSearch(Game *g, int depth);


static inline void printIsAttacked(const Game *g, Square sq, PieceColor bySide) {
    printf("%s is %s by %s\n", squareToASCII[sq], (isSquareAttacked(g, sq, bySide)) ? "attacked" : "not attacked", (bySide == WHITE) ? "White" : "Black");
}

static inline void printInCheck(const Game *g, PieceColor side) {
    printf("%s %s in check\n", (side == WHITE) ? "White King" : "Black King", (inCheck(g, side)) ? "is" : "is not");
}

#endif