#include <stdbool.h>
#include <time.h>
#include "search/search.h"
#include "position/move.h"
#include "position/board.h"
#include "movegen/move_gen.h"
#include "eval/eval.h"
#include "movegen/attack.h"
#include "movegen/move_ordering.h"
#include "search/tt.h"
#include "search/quiescence.h"

static int negamax(Game *g, SearchContext *search, int depthRemaining, int alpha, int beta);
static Move ttGetBestMove(ZobristHash hash, int depthRemaining);
static double elapsedSeconds(const struct timespec *start, const struct timespec *end);

BestMove searchBestMove(Game *g, int searchDepth, SearchContext *search) {
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);

    //--------------------------------------------------

    BestMove best = {
        .move  = NO_MOVE, 
        .score = 0
    };

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return best;
    }

    //--------------------------------------------------

    for (int d = 1; d <= searchDepth; d++) {
        Move ttMove = ttGetBestMove(g->positionHash, d - 1);

        //--------------------------------------------------

        BestMove iterBest = {
            .move  = NO_MOVE, 
            .score = 0
        };

        ScoredMove scoredMoveList[moveCount];
        scoreMoves(moveList, moveCount, scoredMoveList, ttMove);

        //--------------------------------------------------

        int alpha = -SEARCH_INF; // current best
        int beta = SEARCH_INF;   // cutoff threshold

        //--------------------------------------------------

        for (int currID = 0; currID < moveCount; currID++) {
            pickNextMove(scoredMoveList, moveCount, currID);
            Move currMove = scoredMoveList[currID].move;

            makeMove(g, currMove);
            int currMoveScore = -negamax(g, search, d - 1, -beta, -alpha);
            unmakeMove(g);

            if (currMoveScore > alpha) {
                alpha = currMoveScore;
                iterBest.move  = currMove;
                iterBest.score = currMoveScore;
            }
        }

        best = iterBest;
    }

    //--------------------------------------------------

    timespec_get(&end, TIME_UTC);
    search->elapsedTime = elapsedSeconds(&start, &end);

    return best;
}


static int negamax(Game *g, SearchContext *search, int depthRemaining, int alpha, int beta) {
    search->nodes++;

    int alphaOrg = alpha;
    int betaOrg  = beta;

    //--------------------------------------------------

    TTEntry *ttEntry = ttProbe(g->positionHash);
    Move ttMove = ttGetBestMove(g->positionHash, depthRemaining);

    if (ttEntry && ttEntry->depth >= depthRemaining) {
        int storedScore = ttEntry->score;

        switch (ttEntry->flag) {
            case TT_EXACT:
                return storedScore;

            case TT_LOWERBOUND:
                if (storedScore >= beta) {
                    return storedScore;
                }

                alpha = (storedScore > alpha) ? storedScore : alpha;

                break;

            case TT_UPPERBOUND:
                if (storedScore <= alpha) {
                    return storedScore;
                }

                beta = (storedScore < beta) ? storedScore : beta;

                break;
        }
    }

    //--------------------------------------------------

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return (inCheck(g, g->sideToMove)) ? -(MATE_SCORE - g->ply) : DRAW_SCORE;
    }

    if (depthRemaining == 0) {
        return quiescence(g, search, alpha, beta);
    }

    //--------------------------------------------------

    ScoredMove scoredMoveList[moveCount];
    scoreMoves(moveList, moveCount, scoredMoveList, ttMove);

    BestMove best = {
        .move  = NO_MOVE, 
        .score = -SEARCH_INF
    };

    //--------------------------------------------------

    for (int currID = 0; currID < moveCount; currID++) {
        pickNextMove(scoredMoveList, moveCount, currID);
        Move currMove = scoredMoveList[currID].move;

        makeMove(g, currMove);
        int currMoveScore = -negamax(g, search, depthRemaining - 1, -beta, -alpha);
        unmakeMove(g);

        if (currMoveScore > best.score) {
            best.move  = currMove;
            best.score = currMoveScore;
        }

        if (best.score > alpha) {
            alpha = best.score;
        }

        if (alpha >= beta) {
            break;
        }
    }

    //--------------------------------------------------

    TTFlag flag;

    if (best.score <= alphaOrg) {
        flag = TT_UPPERBOUND;
    } else if (best.score >= betaOrg) {
        flag = TT_LOWERBOUND;
    } else {
        flag = TT_EXACT;
    }

    ttStore(g->positionHash, best.move, best.score, depthRemaining, flag);

    //--------------------------------------------------

    return alpha;
}


static Move ttGetBestMove(ZobristHash hash, int depthRemaining) {
    TTEntry *ttEntry = ttProbe(hash);

    Move ttMove = NO_MOVE;

    if (ttEntry && ttEntry->depth >= depthRemaining) {
        ttMove = ttEntry->bestMove;
    }

    return ttMove;
}


static double elapsedSeconds(const struct timespec *start, const struct timespec *end) {
    return (double)(end->tv_sec - start->tv_sec) + (end->tv_nsec - start->tv_nsec) / 1e9;
}