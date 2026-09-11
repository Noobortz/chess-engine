#ifndef SEARCH_TEST_H
#define SEARCH_TEST_H

// -----------------------------------------------

#include "position/game.h"
#include "debug/debug_funcs.h"

#define SEARCH_TEST_TIME_LIMIT 100000

// -----------------------------------------------

typedef struct {
    char id[MAX_STR_LENGTH];
    char position[MAX_FEN_LENGTH];

    int bestMoveCount;
    char bestMoves[MAX_MOVE_COUNT][MAX_SAN_LENGTH];
} SearchTest;

// -----------------------------------------------

void searchTest(int depth);
void printSearch(Game *g, int depth);

// -----------------------------------------------

#endif