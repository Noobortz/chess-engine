#ifndef MOVE_GEN_H
#define MOVE_GEN_H

#define MAX_MOVE_COUNT 256

#include <stdlib.h>
#include <stdbool.h>
#include "game.h"
#include "move.h"
#include "types.h"

void generateMoves(Game *g, Move moveList[], int *moveCount);

#endif