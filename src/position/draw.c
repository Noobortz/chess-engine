#include "position/draw.h"
#include "position/game.h"
#include "util/bit_funcs.h"

// -----------------------------------------------

bool isInsufficientMaterial(const Game *g) {
    int minorPieceCount = countBit(
        g->board.Bitboards[WHITE][BISHOP] | g->board.Bitboards[BLACK][BISHOP] | 
        g->board.Bitboards[WHITE][KNIGHT] | g->board.Bitboards[BLACK][KNIGHT]
    );

    // Check pawn/rook/queen -------------------------
    if (
        g->board.Bitboards[WHITE][PAWN]  || g->board.Bitboards[BLACK][PAWN]  ||
        g->board.Bitboards[WHITE][ROOK]  || g->board.Bitboards[BLACK][ROOK]  ||
        g->board.Bitboards[WHITE][QUEEN] || g->board.Bitboards[BLACK][QUEEN]
    ) {
        return false;
    }

    // Zero bishops/knights --------------------------
    if (!minorPieceCount) {
        return true;
    }

    // Exactly one bishop/knight ---------------------
    if (minorPieceCount == 1) {
        return true;
    }

    // Exactly two bishops, one per side -------------
    if (
        countBit(g->board.Bitboards[WHITE][BISHOP]) == 1 &&
        countBit(g->board.Bitboards[BLACK][BISHOP]) == 1
    ) {
        Square whiteBishopSq = getLSB(g->board.Bitboards[WHITE][BISHOP]);
        Square blackBishopSq = getLSB(g->board.Bitboards[BLACK][BISHOP]);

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

    int start = g->ply - g->halfmoveClock;

    if (start < 0) {
        start = 0;
    }

    for (int i = start; i < g->ply; i++) {
        if (g->positionHash == g->positionHistory[i].positionHash) {
            repetition++;
        }

        if (repetition >= 2) {
            return true;
        }
    }

    return false;
}


bool isFivefoldRepetition(const Game *g) {
    int repetition = 0;

    int start = g->ply - g->halfmoveClock;

    if (start < 0) {
        start = 0;
    }

    for (int i = start; i < g->ply; i++) {
        if (g->positionHash == g->positionHistory[i].positionHash) {
            repetition++;
        }

        if (repetition >= 4) {
            return true;
        }
    }

    return false;
}