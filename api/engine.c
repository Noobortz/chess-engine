#include <stdio.h>
#include "api/engine.h"
#include "movegen/attack.h"
#include "position/zobrist.h"
#include "search/search.h"
#include "search/tt.h"
#include "movegen/move_gen.h"
#include "io/fen.h"
#include "position/draw.h"
#include "session/game_config.h"

// -----------------------------------------------

// Start/End
void engineInit(size_t mb) {
    initAttackTables();
    initZobrist();
    ttInit(mb);
}


void engineShutdown(void) {
    ttFree();
}


// Game lifetime
Game *engineCreateGame(void) {
    Game *g = malloc(sizeof(Game));

    if (g == NULL) {
        return NULL;
    }

    initGame(g);

    return g;
}


void engineDestroyGame(Game *g) {
    free(g);
}


// Game
void engineNewGame(Game *g) {
    initGame(g);
}


bool engineLoadFEN(Game *g, const char *fen) {
    return loadFEN(g, fen);
}


Piece engineGetPiece(const Game *g, Square sq) {
    return getPiece(&g->board, sq);
}


PieceColor engineGetSideToMove(const Game *g) {
    return g->sideToMove;
}


bool engineMakeMove(Game *g, Move move) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    for (int i = 0; i < moveCount; i++) {
        if (isSameMove(move, moveList[i])) {
            makeMove(g, move);

            return true;
        }
    }

    return false;
}


bool engineUnmakeMove(Game *g) {
    if (g->ply == 0) {
        return false;
    }

    unmakeMove(g);

    return true;
}


int engineGetLegalMoves(Game *g, Move moveList[]) {
    return generateMoves(g, moveList);
}


bool engineSearchBestMove(Game *g, int depth, uint64_t timeLimit, Move *bestMove) {
    if (depth <= 0) {
        return false;
    }

    SearchContext search = {0};
    search.timeLimit = timeLimit;
    
    BestMove result = searchBestMove(g, depth, &search);

    if (isSameMove(result.move, NO_MOVE)) {
        return false;
    }

    *bestMove = result.move;

    return true;
}


PositionStatus engineGetPositionStatus(Game *g) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);
    bool check = inCheck(g, g->sideToMove);

    if (check) {
        return (moveCount == 0) ? POSITION_CHECKMATE : POSITION_CHECK;
    }

    if (moveCount == 0) {
        return POSITION_STALEMATE;
    }

    return (isInsufficientMaterial(g) ||
            isFiftyMoveRule(g)        ||
            isSeventyFiveMoveRule(g)  ||
            isThreefoldRepetition(g)  ||
            isFivefoldRepetition(g)
        ) ? POSITION_DRAW : POSITION_NORMAL;
}


DrawReason engineGetDrawReason(const Game *g) {
    if (isInsufficientMaterial(g)) {
        return DRAW_INSUFFICIENT_MATERIAL;
    }

    if (isFiftyMoveRule(g)) {
        return DRAW_FIFTY_MOVE;
    }

    if (isSeventyFiveMoveRule(g)) {
        return DRAW_SEVENTY_FIVE_MOVE;
    }

    if (isThreefoldRepetition(g)) {
        return DRAW_THREEFOLD_REPETITION;
    }

    if (isFivefoldRepetition(g)) {
        return DRAW_FIVEFOLD_REPETITION;
    }
    
    return DRAW_NONE;
}


GameConfig *engineCreateGameConfig(void) {
    GameConfig *gameConfig = malloc(sizeof(GameConfig));

    if (gameConfig == NULL) {
        return NULL;
    }

    initGameConfig(gameConfig);

    return gameConfig;
}


void engineConfigureGameConfig(GameConfig *gameConfig, GameMode gameMode, PieceColor humanSide, int depth1, int depth2) {
    configureGameConfig(
        gameConfig, 
        gameMode, 
        humanSide, 
        depth1, 
        depth2
    );
}


GameMode engineGetGameMode(GameConfig *gameConfig) {
    return gameConfig->gameMode;
}


PlayerType engineGetPlayerType(GameConfig *gameConfig, PieceColor side) {
    if (gameConfig->p1.side == side) {
        return gameConfig->p1.playerConfig.type;
    }
    
    if (gameConfig->p2.side == side) {
        return gameConfig->p2.playerConfig.type;
    }

    return NO_PLAYER_TYPE;
}


int engineGetPlayerDepth(GameConfig *gameConfig, PieceColor side) {
    if (gameConfig->p1.side == side) {
        return gameConfig->p1.playerConfig.depth;
    }
    
    if (gameConfig->p2.side == side) {
        return gameConfig->p2.playerConfig.depth;
    }

    return 0;
}