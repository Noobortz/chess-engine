#include "move_ordering.h"
#include "move.h"

void scoreMoves(const Move moves[], int moveCount, ScoredMove scoredMoves[]) {
    for (int i = 0; i < moveCount; i++) {
        ScoredMove *currScoredMove = &scoredMoves[i];
        const Move *move = &moves[i];

        *currScoredMove = (ScoredMove){*move, 0};

        if (!isNoPiece(move->captured)) {
            currScoredMove->orderScore += CAPTURE_SCORE;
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