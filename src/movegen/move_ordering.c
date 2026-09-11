#include "movegen/move_ordering.h"
#include "position/move.h"
#include "position/types.h"

// -----------------------------------------------

static const int MVV_LVA[5][5] = {
    // Attacker:    P   N   B   R   Q
    /* Victim P */ {14, 13, 12, 11, 10},
    /* Victim N */ {24, 23, 22, 21, 20},
    /* Victim B */ {34, 33, 32, 31, 30},
    /* Victim R */ {44, 43, 42, 41, 40},
    /* Victim Q */ {54, 53, 52, 51, 50}
};

// -----------------------------------------------

void scoreMoves(const Move moves[], int moveCount, ScoredMove scoredMoves[], Move ttMove) {
    for (int i = 0; i < moveCount; i++) {
        ScoredMove *currScoredMove = &scoredMoves[i];
        Move move = moves[i];

        *currScoredMove = (ScoredMove){move, 0};

        if (move.flags & FLAG_CAPTURE) {
            PieceType victim   = move.captured.type;
            PieceType attacker = move.piece.type;

            currScoredMove->orderScore +=
                CAPTURE_SCORE + MVV_LVA[victim][attacker];
        }

        if (!isSameMove(ttMove, NO_MOVE) && isSameMove(move, ttMove)) {
            currScoredMove->orderScore += TT_MOVE_SCORE;
        }
    }
}


void pickNextMove(ScoredMove scoredMoves[], int moveCount, int currID) {
    int topMoveID = currID;

    for (int i = currID + 1; i < moveCount; i++) {
        if (scoredMoves[i].orderScore > scoredMoves[topMoveID].orderScore) {
            topMoveID = i;
        }
    }

    if (topMoveID != currID) {
        ScoredMove temp = scoredMoves[currID];
        scoredMoves[currID] = scoredMoves[topMoveID];
        scoredMoves[topMoveID] = temp;
    }
}