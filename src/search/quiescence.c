#include "search/quiescence.h"
#include "eval/eval.h"
#include "movegen/move_gen.h"
#include "position/move.h"
#include "movegen/move_ordering.h"
#include "movegen/attack.h"

static int generateCaptures(Game *g, Move moveList[]);

int quiescence(Game *g, SearchContext *search, int alpha, int beta) {
    search->nodes++;

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = 0;

    if (inCheck(g, g->sideToMove)) {
        moveCount = generateMoves(g, moveList);

        if (moveCount == 0) {
            return -(MATE_SCORE - g->ply);
        }
    } else {
        int standPat = evaluate(g);

        if (standPat >= beta) {
            return standPat;
        }

        if (standPat > alpha) {
            alpha = standPat;
        }

        //--------------------------------------------------

        moveCount = generateCaptures(g, moveList);

        if (moveCount == 0) {
            return alpha;
        }
    }

    //--------------------------------------------------

    ScoredMove scoredMoveList[moveCount];
    scoreMoves(moveList, moveCount, scoredMoveList, NO_MOVE);

    //--------------------------------------------------

    for (int currID = 0; currID < moveCount; currID++) {
        pickNextMove(scoredMoveList, moveCount, currID);
        Move currMove = scoredMoveList[currID].move;

        makeMove(g, currMove);
        int currMoveScore = -quiescence(g, search, -beta, -alpha);
        unmakeMove(g);

        if (currMoveScore > alpha) {
            alpha = currMoveScore;
        }

        if (alpha >= beta) {
            break;
        }
    }

    //--------------------------------------------------

    return alpha;
}


static int generateCaptures(Game *g, Move captureList[]) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    int captureCount = 0;
    for (int i = 0; i < moveCount; i++) {
        Move move = moveList[i];

        if (move.flags & FLAG_CAPTURE) {
            captureList[captureCount++] = move;
        }
    }

    return captureCount;
}