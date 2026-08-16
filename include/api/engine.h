#ifndef ENGINE_H
#define ENGINE_H

#include "position/game.h"

// Start/End
void engineInit(size_t mb);
void engineShutdown(void);

// Game
void engineNewGame(Game *g);
Piece engineGetPiece(const Game *g, Square sq);
bool engineMakeMove(Game *g, Move move);
bool engineUndoMove(Game *g);
int engineGetLegalMoves(Game *g, Move moveList[]);

#endif