#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>
#include "move.h"
#include "game.h"

Move searchBestMove(Game *g, int depth);

#endif