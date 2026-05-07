#ifndef MOVE_GEN_BB_H
#define MOVE_GEN_BB_H

#define MAX_MOVE_COUNT 256

#include <stdlib.h>
#include <stdbool.h>
#include "game.h"
#include "move.h"
#include "types.h"

void generateMovesBB(Game *g, Move moveList[], int *moveCount);

#endif