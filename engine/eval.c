#include "eval.h"
#include "board.h"
#include "bit_funcs.h"
#include "game.h"
#include "piece.h"
#include "types.h"

#include "debug.h"

static const int PieceValue[] = {100, 320, 330, 500, 900, 0, 0};

static int evaluateMaterial(const Board *b, PieceColor side);

int evaluate(const Game *g) {
    int whiteMaterial = evaluateMaterial(&g->board, WHITE);
    int blackMaterial = evaluateMaterial(&g->board, BLACK);

    int score = whiteMaterial - blackMaterial;

    return (g->turn == WHITE) ? score : -score;
}

static int evaluateMaterial(const Board *b, PieceColor side) {
    int score = 0;

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int pieceCount = countBits(b->bitboards[side][type]);

        score += pieceCount * PieceValue[type];
    }

    return score;
}