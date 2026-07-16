#ifndef EVAL_H
#define EVAL_H

#define MATE_SCORE 32000
#define DRAW_SCORE 0

#include "game.h"

extern const int PieceValue[7];

int evaluate(const Game *g);

#endif