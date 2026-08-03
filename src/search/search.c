#include <stdbool.h>
#include <time.h>
#include "search/search.h"
#include "position/move.h"
#include "position/board.h"
#include "movegen/move_gen.h"
#include "eval/eval.h"
#include "movegen/attack.h"
#include "movegen/move_ordering.h"

static int negamax(Game *g, SearchContext *search, int depth, int alpha, int beta);
static double elapsedSeconds(const struct timespec *start, const struct timespec *end);

BestMove searchBestMove(Game *g, int depth, SearchContext *search) {
    search->nodes++;

    struct timespec start, end;
    timespec_get(&start, TIME_UTC);

    //--------------------------------------------------

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    BestMove best = {NO_MOVE, 0};

    if (moveCount == 0) {
        return best;
    }

    ScoredMove scoredMoveList[moveCount];
    scoreMoves(moveList, moveCount, scoredMoveList);

    int alpha = -SEARCH_INF; // current best
    int beta = SEARCH_INF;   // cutoff threshold

    for (int currID = 0; currID < moveCount; currID++) {
        pickNextMove(scoredMoveList, moveCount, currID);
        Move currMove = scoredMoveList[currID].move;

        makeMove(g, &currMove);
        int currMoveScore = -negamax(g, search, depth - 1, -beta, -alpha);
        unmakeMove(g);

        if (currMoveScore > alpha) {
            alpha = currMoveScore;
            best.move = currMove;
            best.score = currMoveScore;
        }
    }

    //--------------------------------------------------

    timespec_get(&end, TIME_UTC);
    search->elapsedTime = elapsedSeconds(&start, &end);

    return best;
}


static int negamax(Game *g, SearchContext *search, int depth, int alpha, int beta) {
    search->nodes++;

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return (inCheck(g, g->sideToMove)) ? -(MATE_SCORE - g->ply) : DRAW_SCORE;
    }
    
    if (depth == 0) {
        return evaluate(g);
    }

    ScoredMove scoredMoveList[moveCount];
    scoreMoves(moveList, moveCount, scoredMoveList);

    int bestScore = -SEARCH_INF;

    for (int currID = 0; currID < moveCount; currID++) {
        pickNextMove(scoredMoveList, moveCount, currID);
        Move currMove = scoredMoveList[currID].move;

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


static double elapsedSeconds(const struct timespec *start, const struct timespec *end) {
    return (double)(end->tv_sec - start->tv_sec) + (end->tv_nsec - start->tv_nsec) / 1e9;
}