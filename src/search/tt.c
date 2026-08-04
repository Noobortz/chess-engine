#include <stdlib.h>
#include "search/tt.h"

static size_t roundDownPowOf2(size_t n);

static TranspositionTable tt;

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


bool ttProbe(void) {

}


void ttStore(void) {

}