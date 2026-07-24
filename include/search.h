#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>
#include <stdint.h>
#include "move.h"
#include "game.h"

typedef struct {
    uint64_t nodes;
    double time;
} SearchContext;

Move searchBestMove(Game *g, int depth, SearchContext *search);

#endif