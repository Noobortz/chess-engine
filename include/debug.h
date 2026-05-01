#ifndef DEBUG_H
#define DEBUG_H

#include "game.h"

void printBoard(const Board *b);
void printBitboard(Bitboard bb);

void printState(const Game *g);
void printMoveList(const Move *moveList, int moveCount);
void printIsAttacked(const Game *g, Square sq, Color bySide);
void printInCheck(const Game *g, Color side);

#endif