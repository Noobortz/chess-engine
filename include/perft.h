#ifndef PERFT_H
#define PERFT_H

#include <stdint.h>
#include "game.h"
#include "fen.h"

typedef struct {
    Move move;
    uint64_t nodes;
} DivideEntry;

uint64_t perft(Game *g, int depth);
uint64_t divide(Game *g, int depth);

#endif