#ifndef TT_H
#define TT_H

// -----------------------------------------------

#include "position/move.h"

// -----------------------------------------------

typedef enum {
    TT_EXACT,
    TT_LOWERBOUND,
    TT_UPPERBOUND
} TTFlag;

typedef struct {
    ZobristHash key;
    Move bestMove;
    int score;
    int depth;
    TTFlag flag;
} TTEntry;

typedef struct {
    TTEntry *entries;
    size_t entryCount;
    size_t mask;
} TranspositionTable;

// -----------------------------------------------

bool ttInit(size_t mb);
void ttFree(void);
void ttClear(void);

TTEntry *ttProbe(ZobristHash hash);
void ttStore(ZobristHash hash, Move bestMove, int score, int depth, TTFlag flag);

// -----------------------------------------------

#endif