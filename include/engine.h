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

typedef enum {
    POSITION_NORMAL,
    POSITION_CHECK,
    POSITION_CHECKMATE,
    POSITION_STALEMATE,
    POSITION_DRAW
} PositionStatus;

typedef enum {
    DRAW_NONE,
    DRAW_INSUFFICIENT_MATERIAL,
    DRAW_FIFTY_MOVE,
    DRAW_SEVENTY_FIVE_MOVE,
    DRAW_THREEFOLD_REPETITION,
    DRAW_FIVEFOLD_REPETITION
} DrawReason;

// Start/End
void engineInit(size_t mb);
void engineShutdown(void);

// Game
void engineNewGame(Game *g);
bool engineLoadFEN(Game *g, const char *fen);

Piece engineGetPiece(const Game *g, Square sq);

bool engineMakeMove(Game *g, Move move);
bool engineUndoMove(Game *g);

int engineGetLegalMoves(Game *g, Move moveList[]);
bool engineSearchBestMove(Game *g, int depth, uint64_t timeLimit, Move *bestMove);

PositionStatus engineGetPositionStatus(Game *g);
DrawReason getDrawReason(const Game *g);

#endif