#include <stdbool.h>
#include <time.h>
#include <string.h>
#include "search/search.h"
#include "position/move.h"
#include "position/board.h"
#include "movegen/move_gen.h"
#include "search/evaluation.h"
#include "movegen/attack.h"
#include "movegen/move_ordering.h"
#include "search/tt.h"
#include "search/quiescence.h"
#include "util/utils.h"
#include "position/draw.h"

// -----------------------------------------------

static int negamax(Game *g, SearchContext *search, int depthRemaining, int alpha, int beta);
static Move ttGetBestMove(ZobristHash hash, int depthRemaining);

// -----------------------------------------------

BestMove searchBestMove(Game *g, int searchDepth, SearchContext *search) {
    search->startTime = getTimeMs();
    search->stop = false;

    // -----------------------------------------------

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return (BestMove){
            .move = NO_MOVE, 
            .score = 0
        };
    }

    BestMove best = (BestMove){
        .move = moveList[0], 
        .score = 0
    };

    // -----------------------------------------------

    for (int d = 1; d <= searchDepth; d++) {
        Move ttMove = ttGetBestMove(g->positionHash, d - 1);

        // -----------------------------------------------

        BestMove iterBest = {
            .move  = NO_MOVE, 
            .score = 0
        };

        ScoredMove scoredMoveList[moveCount];

        scoreMoves(moveList, moveCount, scoredMoveList, ttMove);

        // -----------------------------------------------

        int alpha = -SEARCH_INF;
        int beta = SEARCH_INF;

        // -----------------------------------------------

        for (int currID = 0; currID < moveCount; currID++) {
            pickNextMove(scoredMoveList, moveCount, currID);
            Move currMove = scoredMoveList[currID].move;

            makeMove(g, currMove);
            int currMoveScore = -negamax(g, search, d - 1, -beta, -alpha);
            unmakeMove(g);

            if (search->stop) {
                break;
            }

            if (currMoveScore > alpha) {
                alpha = currMoveScore;
                iterBest.move  = currMove;
                iterBest.score = currMoveScore;
            }
        }

        if (search->stop) {
            break;
        }

        best = iterBest;
    }

    // -----------------------------------------------

    search->elapsedTime = getTimeMs() - search->startTime;

    return best;
}


static int negamax(Game *g, SearchContext *search, int depthRemaining, int alpha, int beta) {
    search->nodes++;

    // -----------------------------------------------

    if (getTimeMs() - search->startTime >= search->timeLimit) {
        search->stop = true;
        return 0;
    }

    if (isThreefoldRepetition(g)) {
        return DRAW_SCORE;
    }

    // -----------------------------------------------

    int alphaOrg = alpha;
    int betaOrg  = beta;

    // -----------------------------------------------

    TTEntry *ttEntry = ttProbe(g->positionHash);
    Move ttMove = ttGetBestMove(g->positionHash, depthRemaining);

    if (ttEntry && ttEntry->depth >= depthRemaining) {
        int storedScore = ttEntry->score;

        switch (ttEntry->flag) {
            case TT_EXACT: {
                return storedScore;
            }

            case TT_LOWERBOUND: {
                if (storedScore >= beta) {
                    return storedScore;
                }

                alpha = (storedScore > alpha) ? storedScore : alpha;

                break;
            }

            case TT_UPPERBOUND: {
                if (storedScore <= alpha) {
                    return storedScore;
                }

                beta = (storedScore < beta) ? storedScore : beta;

                break;
            }
        }
    }

    // -----------------------------------------------

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    if (moveCount == 0) {
        return (inCheck(g, g->sideToMove))
            ? -(MATE_SCORE - g->ply)
            : DRAW_SCORE;
    }

    if (depthRemaining == 0) {
        return quiescence(g, search, alpha, beta);
    }

    // -----------------------------------------------

    ScoredMove scoredMoveList[moveCount];

    scoreMoves(moveList, moveCount, scoredMoveList, ttMove);

    BestMove best = {
        .move  = NO_MOVE,
        .score = -SEARCH_INF
    };

    // -----------------------------------------------

    for (int currID = 0; currID < moveCount; currID++) {
        pickNextMove(scoredMoveList, moveCount, currID);
        Move currMove = scoredMoveList[currID].move;

        makeMove(g, currMove);
        int currMoveScore = -negamax(
            g,
            search,
            depthRemaining - 1,
            -beta,
            -alpha
        );
        unmakeMove(g);

        if (search->stop) {
            return 0;
        }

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

    // -----------------------------------------------

    TTFlag flag;

    if (best.score <= alphaOrg) {
        flag = TT_UPPERBOUND;
    } else if (best.score >= betaOrg) {
        flag = TT_LOWERBOUND;
    } else {
        flag = TT_EXACT;
    }

    ttStore(g->positionHash, best.move, best.score, depthRemaining, flag);

    // -----------------------------------------------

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