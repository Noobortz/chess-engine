#ifndef ATTACKBB_H
#define ATTACKBB_H

#include "game.h"

extern Bitboard pawnAttacks[2][64];
extern Bitboard knightAttacks[64];
extern Bitboard kingAttacks[64];

Bitboard rookAttacks(Square sq, Bitboard occupancy);
Bitboard bishopAttacks(Square sq, Bitboard occupancy);

void initAttackTables(void);
bool isSquareAttackedBB(const Game *g, Square sq, Color bySide);
bool inCheckBB(const Game *g, Color side);

#endif