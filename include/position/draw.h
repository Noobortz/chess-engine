#ifndef DRAW_H
#define DRAW_H

#include "position/game.h"

bool isInsufficientMaterial(const Game *g);
bool isFiftyMoveRule(const Game *g);
bool isSeventyFiveMoveRule(const Game *g);

#endif