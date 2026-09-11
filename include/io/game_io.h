#ifndef GAME_IO_H
#define GAME_IO_H

// -----------------------------------------------

#include <stdbool.h>
#include "position/game.h"

// -----------------------------------------------

bool loadGame(Game *g, const char *FENFile);
bool saveGame(const Game *g, const char *FENFile);

// -----------------------------------------------

#endif