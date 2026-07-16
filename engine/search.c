#include <stdbool.h>
#include <math.h>
#include "search.h"
#include "move.h"
#include "board.h"
#include "move_gen.h"
#include "eval.h"
#include "attack.h"

static int negamax(Game *g, int depth);

Move searchBestMove(Game *g, int depth) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return NO_MOVE;
    }

    Move bestMove = NO_MOVE;
    int bestMoveScore = -INFINITY;

    for (int i = 0; i < moveCount; i++) {
        Move currMove = moveList[i];

        makeMove(g, &currMove);
        int currMoveScore = -negamax(g, depth - 1);
        unmakeMove(g);

        if (currMoveScore > bestMoveScore) {
            bestMoveScore = currMoveScore;
            bestMove = currMove;
        }
    }

    return bestMove;
}


int negamax(Game *g, int depth) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        if (inCheck(g, g->turn)) {
            return -MATE_SCORE;
        }

        return DRAW_SCORE;
    }

    if (depth == 0) {
        return evaluate(g);
    }

    int bestMoveScore = -INFINITY;

    for (int i = 0; i < moveCount; i++) {
        Move currMove = moveList[i];

        makeMove(g, &currMove);
        int currMoveScore = -negamax(g, depth - 1);
        unmakeMove(g);

        if (currMoveScore > bestMoveScore) {
            bestMoveScore = currMoveScore;
        }
    }

    return bestMoveScore;
}