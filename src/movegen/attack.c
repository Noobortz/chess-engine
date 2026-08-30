#include <stdio.h>
#include <stdbool.h>
#include "movegen/attack.h"
#include "position/game.h"
#include "util/bit_funcs.h"
#include "movegen/move_gen.h"

//-------------------------------------------------

Bitboard pawnAttacks[2][64];
Bitboard knightAttacks[64];
Bitboard kingAttacks[64];

static void initPawnAttacks(void);
static void initKnightAttacks(void);
static void initKingAttacks(void);

//-------------------------------------------------

bool isSquareAttacked(const Game *g, Square sq, PieceColor bySide) {
    Bitboard occ = g->board.occupancies[BOTH];

    Bitboard pawns   = g->board.bitboards[bySide][PAWN];
    Bitboard knights = g->board.bitboards[bySide][KNIGHT];
    Bitboard kings   = g->board.bitboards[bySide][KING];
    Bitboard rooks   = g->board.bitboards[bySide][ROOK];
    Bitboard bishops = g->board.bitboards[bySide][BISHOP];
    Bitboard queens  = g->board.bitboards[bySide][QUEEN];

    if (pawnAttacks[flipColor(bySide)][sq] & pawns) {
        return true;
    }

    if (knightAttacks[sq] & knights) {
        return true;
    }

    if (kingAttacks[sq] & kings) {
        return true;
    }

    if (rookAttacks(sq, occ) & (rooks | queens)) {
        return true;
    }

    if (bishopAttacks(sq, occ) & (bishops | queens)) {
        return true;
    }

    return false;
}


void initAttackTables(void) {
    initPawnAttacks();
    initKnightAttacks();
    initKingAttacks();
}


static void initPawnAttacks(void) {
    int whitePawnOffsets[2][2] = {
        {1, 1}, {1, -1}
    };

    int blackPawnOffsets[2][2] = {
        {-1, -1}, {-1, 1}
    };
    
    for (Square sq = a1; sq <= h8; sq++) {
        int rank = rankOf(sq);
        int file = fileOf(sq);

        Bitboard whiteAttacks = 0ULL;
        Bitboard blackAttacks = 0ULL;

        for (int i = 0; i < 2; i++) {
            int newWhiteRank = rank + whitePawnOffsets[i][0];
            int newWhiteFile = file + whitePawnOffsets[i][1];

            if (
                (newWhiteRank >= 0 && newWhiteRank < 8) &&
                (newWhiteFile >= 0 && newWhiteFile < 8)
            ) {
                Square targetSq = newWhiteRank * 8 + newWhiteFile;
                whiteAttacks |= 1ULL << targetSq;
            }
        }

        for (int i = 0; i < 2; i++) {
            int newBlackRank = rank + blackPawnOffsets[i][0];
            int newBlackFile = file + blackPawnOffsets[i][1];

            if (
                (newBlackRank >= 0 && newBlackRank < 8) &&
                (newBlackFile >= 0 && newBlackFile < 8)
            ) {
                Square targetSq = newBlackRank * 8 + newBlackFile;
                blackAttacks |= 1ULL << targetSq;
            }
        }

        pawnAttacks[WHITE][sq] = whiteAttacks;
        pawnAttacks[BLACK][sq] = blackAttacks;
    }
}


static void initKnightAttacks(void) {
    int knightOffsets[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    
    for (Square sq = a1; sq <= h8; sq++) {
        int rank = rankOf(sq);
        int file = fileOf(sq);

        Bitboard attacks = 0ULL;

        for (int i = 0; i < 8; i++) {
            int newRank = rank + knightOffsets[i][0];
            int newFile = file + knightOffsets[i][1];

            if (
                (newRank >= 0 && newRank < 8) &&
                (newFile >= 0 && newFile < 8)
            ) {
                Square targetSq = newRank * 8 + newFile;
                attacks |= 1ULL << targetSq;
            }
        }

        knightAttacks[sq] = attacks;
    }
}


static void initKingAttacks(void) {
    int kingOffsets[8][2] = {
        { 1,  0}, {-1,  0},
        { 0,  1}, { 0, -1},
        { 1,  1}, { 1, -1},
        {-1,  1}, {-1, -1}
    };
    
    for (Square sq = a1; sq <= h8; sq++) {
        int rank = rankOf(sq);
        int file = fileOf(sq);

        Bitboard attacks = 0ULL;

        for (int i = 0; i < 8; i++) {
            int newRank = rank + kingOffsets[i][0];
            int newFile = file + kingOffsets[i][1];

            if (
                (newRank >= 0 && newRank < 8) &&
                (newFile >= 0 && newFile < 8)
            ) {
                Square targetSq = newRank * 8 + newFile;
                attacks |= 1ULL << targetSq;
            }
        }

        kingAttacks[sq] = attacks;
    }
}


Bitboard rookAttacks(Square sq, Bitboard occupancy) {
    int rookOffsets[4][2] = {
        {1, 0}, {-1, 0},
        {0, 1}, {0, -1}
    };

    int rank = rankOf(sq);
    int file = fileOf(sq);

    Bitboard attacks = 0ULL;

    for (int i = 0; i < 4; i++) {
        int newRank = rank + rookOffsets[i][0];
        int newFile = file + rookOffsets[i][1];

        while (
                (newRank >= 0 && newRank < 8) &&
                (newFile >= 0 && newFile < 8)
        ) {
            Square targetSq = newRank * 8 + newFile;
            Bitboard step = 1ULL << targetSq;

            attacks |= step;

            if (occupancy & step) {
                break;
            }

            newRank += rookOffsets[i][0];
            newFile += rookOffsets[i][1];
        }
    }

    return attacks;
}


Bitboard bishopAttacks(Square sq, Bitboard occupancy) {
    int bishopOffsets[4][2] = {
        {1,  1}, {-1, -1},
        {1, -1}, {-1,  1}
    };

    int rank = rankOf(sq);
    int file = fileOf(sq);

    Bitboard attacks = 0ULL;

    for (int i = 0; i < 4; i++) {
        int newRank = rank + bishopOffsets[i][0];
        int newFile = file + bishopOffsets[i][1];

        while (
                (newRank >= 0 && newRank < 8) &&
                (newFile >= 0 && newFile < 8)
        ) {
            Square targetSq = newRank * 8 + newFile;
            Bitboard step = 1ULL << targetSq;

            attacks |= step;

            if ((occupancy & step)) {
                break;
            }

            newRank += bishopOffsets[i][0];
            newFile += bishopOffsets[i][1];
        }
    }

    return attacks;
}


bool inCheck(const Game *g, PieceColor side) {
    Bitboard kingBB = g->board.bitboards[side][KING];

    Square targetSq = getLSB(kingBB);

    return isSquareAttacked(g, targetSq, flipColor(side));
}