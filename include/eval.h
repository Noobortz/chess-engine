#ifndef EVAL_H
#define EVAL_H

#include "game.h"

extern const int PieceValue[7];

int evaluate(const Game *g);

#endif