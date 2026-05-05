#ifndef MOVE_GEN_BB_H
#define MOVE_GEN_BB_H

#define MAX_MOVE_COUNT 256
#define MAX_PIECE_TYPE 6

#include <stdlib.h>
#include <stdbool.h>
#include "game.h"
#include "move.h"
#include "types.h"

/**extern const int pawnForward[2];
extern const int pawnCaptures[2][2];

extern const int knightDirs[8];
extern const int bishopDirs[4];
extern const int rookDirs[4];
extern const int queenDirs[8];
extern const int kingDirs[8];

extern const int dirCount[MAX_PIECE_TYPE];
extern const int* pieceDirs[MAX_PIECE_TYPE];

static inline bool isOnBoard(Square sq) {
    return sq >= 0 && sq < 64;
}

bool canSlide(Square sq, int dir);
bool isValidKnightJump(Square from, Square to);
bool isValidKingStep(Square from, Square to);**/

void generateMovesBB(Game *g, Move moveList[], int *moveCount);

#endif