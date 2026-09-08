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

static const int PieceSquareTable[PIECE_TYPE_COUNT][64] = {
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

static int evaluateMaterial(const Board *b, PieceColor side);

static int evaluatePST(const Board *b, PieceColor side);
static inline Square mirrorSq(Square sq);

// -----------------------------------------------

int evaluate(const Game *g) {
    int whiteMaterial = evaluateMaterial(&g->board, WHITE);
    int blackMaterial = evaluateMaterial(&g->board, BLACK);

    int whitePST = evaluatePST(&g->board, WHITE);
    int blackPST = evaluatePST(&g->board, BLACK);

    int score = (whiteMaterial + whitePST) - (blackMaterial + blackPST);

    return (g->sideToMove == WHITE) ? score : -score;
}


static int evaluateMaterial(const Board *b, PieceColor side) {
    int materialScore = 0;

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int pieceCount = countBits(b->Bitboards[side][type]);

        materialScore += pieceCount * PieceValue[type];
    }

    return materialScore;
}


static int evaluatePST(const Board *b, PieceColor side) {
    int pstScore = 0;

    for (PieceType type = PAWN; type <= KING; type++) {
        Bitboard pieceBB = b->Bitboards[side][type];

        while (pieceBB) {
            Square currSq = popLSB(&pieceBB);

            Square pstSq = (side == WHITE) ? currSq : mirrorSq(currSq);

            pstScore += PieceSquareTable[type][pstSq];
        }
    }

    return pstScore;
}


static inline Square mirrorSq(Square sq) {
    return (7 - rankOf(sq)) * 8 + fileOf(sq);
}