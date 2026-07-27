#ifndef PERFT_H
#define PERFT_H

#include <stdint.h>
#include "game.h"
#include "fen.h"

typedef struct {
    Move move;
    uint64_t nodes;
} DivideEntry;

typedef struct {
    char position[MAX_FEN_LENGTH];
    int depth;
    uint64_t expected;
} PerftTest;

uint64_t perft(Game *g, int depth);
uint64_t divide(Game *g, int depth);
void perfectPerft(void);

#endif