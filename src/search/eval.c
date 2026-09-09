#include "search/eval.h"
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

// -----------------------------------------------

#define MAX_PHASE 24

static const int PhaseScore[PIECE_TYPE_COUNT] = {
    [PAWN]   = 0,
    [KNIGHT] = 1,
    [BISHOP] = 1,
    [ROOK]   = 2,
    [QUEEN]  = 4,
    [KING]   = 0,
};

static const int PieceSquareTableMG[PIECE_TYPE_COUNT][64] = {
    [PAWN] = {
         0,  0,  0,  0,  0,  0,  0,  0,

        10, 10, 10, 10, 10, 10, 10, 10,

         5,  5, 10, 20, 20, 10,  5,  5,

         0,  0,  0, 20, 20,  0,  0,  0,

         5,  5, 10, 25, 25, 10,  5,  5,

        10, 10, 15, 25, 25, 15, 10, 10,

        50, 50, 50, 50, 50, 50, 50, 50,

         0,  0,  0,  0,  0,  0,  0,  0
    },

    [KNIGHT] = {
       -50,-40,-30,-30,-30,-30,-40,-50,

       -40,-20,  0,  5,  5,  0,-20,-40,

       -30,  0, 10, 15, 15, 10,  0,-30,

       -30,  5, 15, 20, 20, 15,  5,-30,

       -30,  5, 15, 20, 20, 15,  5,-30,

       -30,  0, 10, 15, 15, 10,  0,-30,

       -40,-20,  0,  5,  5,  0,-20,-40,

       -50,-40,-30,-30,-30,-30,-40,-50
    },

    [BISHOP] = {
       -20,-10,-10,-10,-10,-10,-10,-20,

       -10,  5,  0,  0,  0,  0,  5,-10,

       -10, 10, 10, 10, 10, 10, 10,-10,

       -10,  0, 10, 10, 10, 10,  0,-10,

       -10,  5,  5, 10, 10,  5,  5,-10,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -20,-10,-10,-10,-10,-10,-10,-20
    },

    [ROOK] = {
         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         5,  5,  5, 10, 10,  5,  5,  5,

        10, 10, 10, 15, 15, 10, 10, 10,

         0,  0,  0,  5,  5,  0,  0,  0
    },

    [QUEEN] = {
       -20,-10,-10,  0,  0,-10,-10,-20,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -10,  0,  5,  5,  5,  5,  0,-10,

         0,  0,  5,  5,  5,  5,  0,  0,

         0,  0,  5,  5,  5,  5,  0,  0,

       -10,  0,  5,  5,  5,  5,  0,-10,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -20,-10,-10,  0,  0,-10,-10,-20
    },

    [KING] = {
       -30,-40,-40,-50,-50,-40,-40,-30,

       -30,-40,-40,-50,-50,-40,-40,-30,

       -30,-40,-40,-50,-50,-40,-40,-30,

       -30,-40,-40,-50,-50,-40,-40,-30,

       -20,-30,-30,-40,-40,-30,-30,-20,

       -10,-20,-20,-20,-20,-20,-20,-10,

        20, 20,  0,  0,  0,  0, 20, 20,

        20, 30, 10,  0,  0, 10, 30, 20
    }
};

static const int PieceSquareTableEG[PIECE_TYPE_COUNT][64] = {
    [PAWN] = {
         0,  0,  0,  0,  0,  0,  0,  0,

         5,  5,  5,  5,  5,  5,  5,  5,

        10, 10, 10, 10, 10, 10, 10, 10,

        15, 15, 15, 20, 20, 15, 15, 15,

        25, 25, 25, 30, 30, 25, 25, 25,

        40, 40, 40, 45, 45, 40, 40, 40,

        60, 60, 60, 60, 60, 60, 60, 60,

         0,  0,  0,  0,  0,  0,  0,  0
    },

    [KNIGHT] = {
       -40,-30,-20,-20,-20,-20,-30,-40,

       -30,-10,  0,  5,  5,  0,-10,-30,

       -20,  0, 10, 15, 15, 10,  0,-20,

       -20,  5, 15, 20, 20, 15,  5,-20,

       -20,  5, 15, 20, 20, 15,  5,-20,

       -20,  0, 10, 15, 15, 10,  0,-20,

       -30,-10,  0,  5,  5,  0,-10,-30,

       -40,-30,-20,-20,-20,-20,-30,-40
    },

    [BISHOP] = {
       -20,-10,-10,-10,-10,-10,-10,-20,

       -10,  5,  0,  0,  0,  0,  5,-10,

       -10, 10, 10, 10, 10, 10, 10,-10,

       -10,  0, 10, 10, 10, 10,  0,-10,

       -10,  5,  5, 10, 10,  5,  5,-10,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -10,  0,  0,  0,  0,  0,  0,-10,

       -20,-10,-10,-10,-10,-10,-10,-20
    },

    [ROOK] = {
         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         0,  0,  0,  5,  5,  0,  0,  0,

         5,  5,  5, 10, 10,  5,  5,  5,

        10, 10, 10, 15, 15, 10, 10, 10,

        15, 15, 15, 20, 20, 15, 15, 15,

         0,  0,  0,  5,  5,  0,  0,  0
    },

    [QUEEN] = {
       -10, -5, -5,  0,  0, -5, -5,-10,

        -5,  0,  0,  0,  0,  0,  0, -5,

        -5,  0,  5,  5,  5,  5,  0, -5,

         0,  0,  5, 10, 10,  5,  0,  0,

         0,  0,  5, 10, 10,  5,  0,  0,

        -5,  0,  5,  5,  5,  5,  0, -5,

        -5,  0,  0,  0,  0,  0,  0, -5,

       -10, -5, -5,  0,  0, -5, -5,-10
    },

    [KING] = {
       -50,-30,-30,-30,-30,-30,-30,-50,

       -30,-10,  0,  0,  0,  0,-10,-30,

       -30,  0, 20, 30, 30, 20,  0,-30,

       -30,  0, 30, 40, 40, 30,  0,-30,

       -30,  0, 30, 40, 40, 30,  0,-30,

       -30,  0, 20, 30, 30, 20,  0,-30,

       -30,-10,  0,  0,  0,  0,-10,-30,

       -50,-30,-30,-30,-30,-30,-30,-50
    }
};

// -----------------------------------------------

static int evaluateMaterial(const Board *b);

static int evaluatePST(const Board *b);
static inline Square mirrorSq(Square sq);
static int evaluateMobility(Game *g);

// -----------------------------------------------

int evaluate(Game *g) {
    int score = 0;

    score += evaluateMaterial(&g->board);
    score += evaluatePST(&g->board);
    score += evaluateMobility(g);

    return (g->sideToMove == WHITE) ? score : -score;
}


static int evaluateMaterial(const Board *b) {
    int whiteMaterialScore = 0;
    int blackMaterialScore = 0;

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int whitePieceCount = countBits(b->Bitboards[WHITE][type]);
        whiteMaterialScore += whitePieceCount * PieceValue[type];

        // -----------------------------------------------

        int blackPieceCount = countBits(b->Bitboards[BLACK][type]);
        blackMaterialScore += blackPieceCount * PieceValue[type];
    }

    return whiteMaterialScore - blackMaterialScore;
}


static int evaluatePST(const Board *b) {
    int mgScore = 0;
    int egScore = 0;
    int phase = 0;

    // -----------------------------------------------

    for (PieceType type = PAWN; type <= KING; type++) {
        Bitboard whitePieceBB = b->Bitboards[WHITE][type];

        while (whitePieceBB) {
            phase += PhaseScore[type];

            Square sq = popLSB(&whitePieceBB);

            mgScore += PieceSquareTableMG[type][sq];
            egScore += PieceSquareTableEG[type][sq];
        }

        // -----------------------------------------------

        Bitboard blackPieceBB = b->Bitboards[BLACK][type];

        while (blackPieceBB) {
            phase += PhaseScore[type];

            Square sq = mirrorSq(popLSB(&blackPieceBB));

            mgScore -= PieceSquareTableMG[type][sq];
            egScore -= PieceSquareTableEG[type][sq];
        }
    }

    // -----------------------------------------------

    if (phase > MAX_PHASE)
        phase = MAX_PHASE;

    return (mgScore * phase + egScore * (MAX_PHASE - phase)) / MAX_PHASE;
}


static inline Square mirrorSq(Square sq) {
    return (7 - rankOf(sq)) * 8 + fileOf(sq);
}


static int evaluateMobility(Game *g) {
    Move moveList[MAX_MOVE_COUNT];

    // -----------------------------------------------

    Game tempGame = *g;
    tempGame.sideToMove = WHITE;
    int whiteMoveCount = generateMoves(&tempGame, moveList);

    // -----------------------------------------------

    tempGame = *g;
    tempGame.sideToMove = BLACK;
    int blackMoveCount = generateMoves(&tempGame, moveList);

    // -----------------------------------------------

    return MOBILITY_WEIGHT * (whiteMoveCount - blackMoveCount);
}