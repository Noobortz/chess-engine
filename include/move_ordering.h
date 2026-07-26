#ifndef MOVE_ORDERING_H
#define MOVE_ORDERING_H

#include "move.h"

typedef struct {
    Move move;
    int orderScore;
} ScoredMove;

#endif