#include "eval/eval.h"
#include "position/board.h"
#include "util/bit_funcs.h"
#include "position/game.h"
#include "position/piece.h"
#include "position/types.h"

#include "debug/debug_funcs.h"

//-------------------------------------------------

static const int PieceValue[] = {100, 320, 330, 500, 900, 0, 0};

static int evaluateMaterial(const Board *b, PieceColor side);

//-------------------------------------------------

int evaluate(const Game *g) {
    int whiteMaterial = evaluateMaterial(&g->board, WHITE);
    int blackMaterial = evaluateMaterial(&g->board, BLACK);

    int score = whiteMaterial - blackMaterial;

    return (g->sideToMove == WHITE) ? score : -score;
}


static int evaluateMaterial(const Board *b, PieceColor side) {
    int score = 0;

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int pieceCount = countBits(b->bitboards[side][type]);

        score += pieceCount * PieceValue[type];
    }

    return score;
}