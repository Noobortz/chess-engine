#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>
#include <stdint.h>
#include "position/move.h"
#include "position/game.h"

typedef struct {
    uint64_t nodes;
    double elapsedTime;
} SearchContext;

typedef struct {
    Move move;
    int score;
} BestMove;

BestMove searchBestMove(Game *g, int searchDepth, SearchContext *search);

#endif