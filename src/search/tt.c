#include <stdlib.h>
#include <string.h>
#include "search/tt.h"

// -----------------------------------------------

static size_t roundDownPowOf2(size_t n);

static TranspositionTable tt;

// -----------------------------------------------

bool ttInit(size_t mb) {
    if (mb == 0) {
        return false;
    }

    size_t entryCount = roundDownPowOf2(mb * 1024 * 1024 / sizeof(TTEntry));

    tt.entries = calloc(entryCount, sizeof(TTEntry));
    if (tt.entries == NULL) {
        return false;
    }

    tt.entryCount = entryCount;
    tt.mask = tt.entryCount - 1;

    return true;
}


static size_t roundDownPowOf2(size_t n) {
    size_t x = 1;

    while (2 * x <= n) {
        x *= 2;
    }

    return x;
}


void ttFree(void) {
    free(tt.entries);

    tt.entries = NULL;
    tt.entryCount = 0;
    tt.mask = 0;
}


void ttClear(void) {
    memset(tt.entries, 0, sizeof(TTEntry) * tt.entryCount);
}


TTEntry *ttProbe(ZobristHash hash) {
    size_t index = hash & tt.mask;
    TTEntry *entry = &tt.entries[index];
    
    if (hash == entry->key) {
        return entry;
    }

    return NULL;
}


void ttStore(ZobristHash hash, Move bestMove, int score, int depth, TTFlag flag) {
    size_t index = hash & tt.mask;
    TTEntry *existing = &tt.entries[index];

    if (existing->key != hash || depth >= existing->depth) {
        TTEntry entry = {hash, bestMove, score, depth, flag};
        tt.entries[index] = entry;
    }
}