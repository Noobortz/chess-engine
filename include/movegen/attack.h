#ifndef ATTACK_H
#define ATTACK_H

// -----------------------------------------------

#include "position/game.h"

// -----------------------------------------------

extern Bitboard PawnAttacks[2][64]; // [PieceColor][Square]
extern Bitboard KnightAttacks[64];  // [Square]
extern Bitboard KingAttacks[64];    // [Square]

// -----------------------------------------------

Bitboard rookAttacks(Square sq, Bitboard occupancy);
Bitboard bishopAttacks(Square sq, Bitboard occupancy);

void initAttackTables(void);
bool isSquareAttacked(const Game *g, Square sq, PieceColor bySide);
bool inCheck(const Game *g, PieceColor side);

// -----------------------------------------------

#endif