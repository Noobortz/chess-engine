#include "eval/eval.h"
#include "position/board.h"
#include "util/bit_funcs.h"
#include "position/game.h"
#include "position/piece.h"
#include "position/types.h"

#include "debug/debug_funcs.h"

// -----------------------------------------------

static const int PieceValue[PIECE_TYPE_COUNT] = {
    [PAWN]   = 100,
    [KNIGHT] = 320,
    [BISHOP] = 330,
    [ROOK]   = 500,
    [QUEEN]  = 900,
    [KING]   = 0,
};

static int evaluateMaterial(const Board *b, PieceColor side);

// -----------------------------------------------

int evaluate(const Game *g) {
    int whiteMaterial = evaluateMaterial(&g->board, WHITE);
    int blackMaterial = evaluateMaterial(&g->board, BLACK);

    int score = whiteMaterial - blackMaterial;

    return (g->sideToMove == WHITE) ? score : -score;
}


static int evaluateMaterial(const Board *b, PieceColor side) {
    int score = 0;

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int pieceCount = countBits(b->Bitboards[side][type]);

        score += pieceCount * PieceValue[type];
    }

    return score;
}