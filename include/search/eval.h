#ifndef EVAL_H
#define EVAL_H

#include <limits.h>
#include "position/game.h"

#define MATE_SCORE 32000
#define DRAW_SCORE 0
#define MOBILITY_WEIGHT 1

#define KNIGHT_DEVELOPMENT_BONUS 10
#define BISHOP_DEVELOPMENT_BONUS 10
#define CASTLING_BONUS 20

#define SEARCH_INF INT_MAX

int evaluate(Game *g);

#endif