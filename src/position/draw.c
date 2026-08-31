#include "position/draw.h"
#include "position/game.h"
#include "util/bit_funcs.h"

bool isInsufficientMaterial(const Game *g) {
    int minorPieceCount = countBits(
        g->board.bitboards[WHITE][BISHOP] | g->board.bitboards[BLACK][BISHOP] | 
        g->board.bitboards[WHITE][KNIGHT] | g->board.bitboards[BLACK][KNIGHT]
    );

    // Check pawn/rook/queen ---------------------------
    if (
        g->board.bitboards[WHITE][PAWN]  || g->board.bitboards[BLACK][PAWN]  ||
        g->board.bitboards[WHITE][ROOK]  || g->board.bitboards[BLACK][ROOK]  ||
        g->board.bitboards[WHITE][QUEEN] || g->board.bitboards[BLACK][QUEEN]
    ) {
        return false;
    }

    // Zero bishops/knights ----------------------------
    if (!minorPieceCount) {
        return true;
    }

    // Exactly one bishop/knight -----------------------
    if (minorPieceCount == 1) {
        return true;
    }

    // Exactly two bishops, one per side ---------------
    if (
        countBits(g->board.bitboards[WHITE][BISHOP]) == 1 &&
        countBits(g->board.bitboards[BLACK][BISHOP]) == 1
    ) {
        Square whiteBishopSq = getLSB(g->board.bitboards[WHITE][BISHOP]);
        Square blackBishopSq = getLSB(g->board.bitboards[BLACK][BISHOP]);

        if (
            ((fileOf(whiteBishopSq) + rankOf(whiteBishopSq)) % 2) == 
            ((fileOf(blackBishopSq) + rankOf(blackBishopSq)) % 2)
        ) {
            return true;
        }
    }

    return false;
}


bool isFiftyMoveRule(const Game *g) {
    return g->halfmoveClock >= 100;
}


bool isSeventyFiveMoveRule(const Game *g) {
    return g->halfmoveClock >= 150;
}


bool isThreefoldRepetition(const Game *g) {
    int repetition = 0;

    for (int i = 0; i <= g->ply; i++) {
        if (g->positionHash == g->positionHistory[i].positionHash) {
            repetition++;
        }

        if (repetition >= 3) {
            return true;
        }
    }

    return false;
}


bool isFivefoldRepetition(const Game *g) {
    int repetition = 0;

    for (int i = 0; i <= g->ply; i++) {
        if (g->positionHash == g->positionHistory[i].positionHash) {
            repetition++;
        }

        if (repetition >= 5) {
            return true;
        }
    }

    return false;
}