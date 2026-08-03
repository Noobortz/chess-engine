#ifndef MOVE_ORDERING_H
#define MOVE_ORDERING_H

#include "position/move.h"

#define CAPTURE_SCORE 1000

typedef struct {
    Move move;
    int orderScore;
} ScoredMove;

void scoreMoves(const Move moves[], int moveCount, ScoredMove scoredMoves[]);
void pickNextMove(ScoredMove scoredMoves[], int moveCount, int currID);

#endif