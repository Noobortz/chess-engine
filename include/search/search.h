#ifndef SEARCH_H
#define SEARCH_H

// -----------------------------------------------

#include <stdbool.h>
#include <stdint.h>
#include "position/move.h"
#include "position/game.h"

// -----------------------------------------------

#define MAX_KILLER_MOVES 2

typedef struct {
    uint64_t nodes;

    uint64_t startTime;
    uint64_t timeLimit;
    bool stop;

    uint64_t elapsedTime;
} SearchContext;

typedef struct {
    Move move;
    int score;
} BestMove;

// -----------------------------------------------

BestMove searchBestMove(Game *g, int searchDepth, SearchContext *search);

// -----------------------------------------------

#endif