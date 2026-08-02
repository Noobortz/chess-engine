#include "eval/eval.h"
#include "board/board.h"
#include "util/bit_funcs.h"
#include "board/game.h"
#include "board/piece.h"
#include "board/types.h"

#include "debug/debug_funcs.h"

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