#ifndef QUIESCENCE_H
#define QUIESCENCE_H

// -----------------------------------------------

#include "position/game.h"
#include "search/search.h"

// -----------------------------------------------

int quiescence(Game *g, SearchContext *search, int alpha, int beta);

// -----------------------------------------------

#endif