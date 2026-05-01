#ifndef ATTACK_H
#define ATTACK_H

#include "game.h"

bool isSquareAttacked(const Game *g, Square sq, Color bySide);
bool inCheck(const Game *g, Color side);

#endif