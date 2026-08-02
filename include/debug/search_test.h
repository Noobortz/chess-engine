#ifndef SEARCH_TEST_H
#define SEARCH_TEST_H

#include "board/game.h"
#include "debug/debug_funcs.h"

typedef struct {
    char id[MAX_STR_LENGTH];
    char position[MAX_FEN_LENGTH];

    int bestMoveCount;
    char bestMoves[MAX_MOVE_COUNT][MAX_SAN_LENGTH];
} SearchTest;

void searchTest(int depth);
void printSearch(Game *g, int depth);

#endif