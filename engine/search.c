#include <stdbool.h>
#include <math.h>
#include <time.h>
#include "search.h"
#include "move.h"
#include "board.h"
#include "move_gen.h"
#include "eval.h"
#include "attack.h"

static int negamax(Game *g, SearchContext *search, int depth, int alpha, int beta);

static double elapsedSeconds(const struct timespec *start, const struct timespec *end);


Move searchBestMove(Game *g, int depth, SearchContext *search) {
    struct timespec start, end;

    timespec_get(&start, TIME_UTC);

    //--------------------------------------------------

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return NO_MOVE;
    }

    Move bestMove = NO_MOVE;

    int alpha = -INFINITY; // current best
    int beta = INFINITY; // cutoff threshold

    for (int i = 0; i < moveCount; i++) {
        search->nodes++;
        Move currMove = moveList[i];

        makeMove(g, &currMove);
        int currMoveScore = -negamax(g, &search, depth - 1, -beta, -alpha);
        unmakeMove(g);

        if (currMoveScore > alpha) {
            alpha = currMoveScore;
            bestMove = currMove;
        }
    }

    //--------------------------------------------------

    timespec_get(&end, TIME_UTC);
    search->time = elapsedSeconds(&start, &end);

    return bestMove;
}


int negamax(Game *g, SearchContext *search, int depth, int alpha, int beta) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        if (inCheck(g, g->turn)) {
            return -(MATE_SCORE - g->ply);
        }

        return DRAW_SCORE;
    }

    if (depth == 0) {
        return evaluate(g);
    }

    int bestScore = -INFINITY;

    for (int i = 0; i < moveCount; i++) {
        search->nodes++;

        Move currMove = moveList[i];

        makeMove(g, &currMove);
        int currMoveScore = -negamax(g, search, depth - 1, -beta, -alpha);
        unmakeMove(g);

        if (currMoveScore > bestScore) {
            bestScore = currMoveScore;
        }

        if (bestScore > alpha) {
            alpha = bestScore;
        }

        if (alpha >= beta) {
            break;
        }
    }

    return bestScore;
}


double elapsedSeconds(const struct timespec *start, const struct timespec *end) {
    return (end->tv_sec - start->tv_sec) + (end->tv_nsec - start->tv_nsec) / 1e9;
}