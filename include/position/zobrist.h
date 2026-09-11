#ifndef ZOBRIST_H
#define ZOBRIST_H

// -----------------------------------------------

#include "position/game.h"

#define CASTLE_RIGHTS_NB 16
#define FILE_NB 8

// -----------------------------------------------

extern ZobristHash pieceKeys[2][6][64]; // [PieceColor][PieceType][Square]
extern ZobristHash sideKey;
extern ZobristHash castleKeys[16]; // [CastleRights]
extern ZobristHash epKeys[8]; // [file]

// -----------------------------------------------

void initZobrist(void);
ZobristHash generateHash(const Game *g);

// -----------------------------------------------

#endif