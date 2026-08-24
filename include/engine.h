#ifndef ENGINE_H
#define ENGINE_H

#include "position/game.h"
#include "player.h"

typedef enum {
    GAME_MODE_PVP,
    GAME_MODE_PVE,
    GAME_MODE_EVE
} GameMode;

typedef struct {
    GameMode gameMode;
    Player p1;
    Player p2;
} GameConfig;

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