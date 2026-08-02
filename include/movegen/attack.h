#ifndef ATTACK_H
#define ATTACK_H

#include "board/game.h"

extern Bitboard pawnAttacks[2][64];
extern Bitboard knightAttacks[64];
extern Bitboard kingAttacks[64];

Bitboard rookAttacks(Square sq, Bitboard occupancy);
Bitboard bishopAttacks(Square sq, Bitboard occupancy);

void initAttackTables(void);
bool isSquareAttacked(const Game *g, Square sq, PieceColor bySide);
bool inCheck(const Game *g, PieceColor side);

#endif