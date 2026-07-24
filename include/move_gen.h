#ifndef MOVE_GEN_H
#define MOVE_GEN_H

#include <stdlib.h>
#include <stdbool.h>
#include "game.h"
#include "move.h"
#include "types.h"

#define MAX_MOVE_COUNT 256

int generateMoves(Game *g, Move moveList[]);

#endif