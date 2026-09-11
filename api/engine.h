#ifndef ENGINE_H
#define ENGINE_H

// -----------------------------------------------

#include "position/game.h"
#include "session/game_config.h"
#include "session/player.h"

// -----------------------------------------------

#define ENGINE_MAX_MOVE_COUNT 256

typedef enum {
    POSITION_NORMAL,
    POSITION_CHECK,
    POSITION_CHECKMATE,
    POSITION_STALEMATE,
    POSITION_DRAW
} PositionStatus;

typedef enum {
    DRAW_INSUFFICIENT_MATERIAL,
    DRAW_FIFTY_MOVE,
    DRAW_SEVENTY_FIVE_MOVE,
    DRAW_THREEFOLD_REPETITION,
    DRAW_FIVEFOLD_REPETITION,
    DRAW_NONE
} DrawReason;

// -----------------------------------------------

// Start/End
void engineInit(size_t mb);
void engineShutdown(void);

// Game lifetime
Game *engineCreateGame(void);
void engineDestroyGame(Game *g);

// Game
void engineNewGame(Game *g);
bool engineLoadFEN(Game *g, const char *fen);

Piece engineGetPiece(const Game *g, Square sq);
PieceColor engineGetSideToMove(const Game *g);

bool engineMakeMove(Game *g, Move move);
bool engineUnmakeMove(Game *g);

int engineGetLegalMoves(Game *g, Move moveList[]);

bool engineSearchBestMove(Game *g, int depth, uint64_t timeLimit, Move *bestMove);

PositionStatus engineGetPositionStatus(Game *g);
DrawReason engineGetDrawReason(const Game *g);

// Game configuration
GameConfig *engineCreateGameConfig(void);
void engineConfigureGameConfig(GameConfig *gameConfig, GameMode gameMode, PieceColor humanSide, int depth1, int depth2);

GameMode engineGetGameMode(GameConfig *gameConfig);
PlayerType engineGetPlayerType(GameConfig *gameConfig, PieceColor side);
int engineGetPlayerDepth(GameConfig *gameConfig, PieceColor side);

// -----------------------------------------------

#endif