#ifndef MOVE_ORDERING_H

#define MOVE_ORDERING_H

// -----------------------------------------------

#include "position/move.h"

#define CAPTURE_SCORE 1000000
#define TT_MOVE_SCORE 2000000
#define LATEST_BEST_SCORE 3000000

// -----------------------------------------------

typedef struct {
    Move move;
    int orderScore;
} ScoredMove;

// -----------------------------------------------

void scoreMoves(const Move moves[], int moveCount, ScoredMove scoredMoves[], Move ttMove);
void pickNextMove(ScoredMove scoredMoves[], int moveCount, int currID);

// -----------------------------------------------

#endif