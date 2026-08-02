#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>
#include <stdint.h>
#include "board/move.h"
#include "board/game.h"

typedef struct {
    uint64_t nodes;
    double elapsedTime;
} SearchContext;

typedef struct {
    Move move;
    int score;
} BestMove;

BestMove searchBestMove(Game *g, int depth, SearchContext *search);

#endif