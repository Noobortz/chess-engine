#ifndef EVAL_H
#define EVAL_H

// -----------------------------------------------

#include <limits.h>
#include "position/game.h"

#define MATE_SCORE 32000
#define DRAW_SCORE 0

#define SEARCH_INF INT_MAX

// -----------------------------------------------

int evaluate(Game *g);

// -----------------------------------------------

#endif