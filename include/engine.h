#ifndef ENGINE_H
#define ENGINE_H

#include "position/game.h"

typedef enum {
    DIFF_EASY   = 3,
    DIFF_MEDIUM = 5,
    DIFF_HARD   = 7
} Difficulty;

typedef struct {
    Difficulty diff;
} EngineConfig;

// Start/End
void engineInit(size_t mb);
void engineShutdown(void);

// Game
void engineNewGame(Game *g);
Piece engineGetPiece(const Game *g, Square sq);
bool engineMakeMove(Game *g, Move move);
bool engineUndoMove(Game *g);
int engineGetLegalMoves(Game *g, Move moveList[]);
bool engineSearchBestMove(Game *g, int depth, Move *bestMove);
PositionStatus engineGetPositionStatus(Game *g);

#endif