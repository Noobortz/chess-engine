#include <stdio.h>
#include "engine.h"
#include "movegen/attack.h"
#include "position/zobrist.h"
#include "search/search.h"
#include "search/tt.h"
#include "movegen/move_gen.h"

// Start/End
void engineInit(size_t mb) {
    initAttackTables();
    initZobrist();
    ttInit(mb);
}


void engineShutdown() {
    ttFree();
}

// Game
void engineNewGame(Game *g) {
    initGame(g);
}


Piece engineGetPiece(const Game *g, Square sq) {
    return getPiece(&g->board, sq);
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


bool engineUndoMove(Game *g) {
    if (g->ply == 0) {
        return false;
    }

    unmakeMove(g);

    return true;
}


int engineGetLegalMoves(Game *g, Move moveList[]) {
    return generateMoves(g, moveList);
}


bool engineSearchBestMove(Game *g, int depth, Move *bestMove) {
    if (depth <= 0) {
        return false;
    }

    SearchContext search;
    BestMove result = searchBestMove(g, depth, &search);

    if (isSameMove(result.move, NO_MOVE)) {
        return false;
    }

    *bestMove = result.move;

    return true;
}


PositionStatus engineGetPositionStatus(Game *g) {
    return getPositionStatus(g);
}