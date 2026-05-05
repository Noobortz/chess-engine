#include <stdio.h>
#include <stdbool.h>
#include "attack_bb.h"
#include "game.h"
#include "bitboard.h"

Bitboard knightAttacks[64];
Bitboard kingAttacks[64];
Bitboard pawnAttacks[2][64];

static void initPawnAttacks(void);
static void initKnightAttacks(void);
static void initKingAttacks(void);
static Bitboard rookAttacks(Square sq, Bitboard occupancy);
static Bitboard bishopAttacks(Square sq, Bitboard occupancy);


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
        int rank = sq / 8;
        int file = sq % 8;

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
        int rank = sq / 8;
        int file = sq % 8;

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
        int rank = sq / 8;
        int file = sq % 8;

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


bool isSquareAttackedBB(const Game *g, Square sq, Color bySide) {
    Bitboard occ = g->board.occupancies[BOTH];

    Bitboard pawns   = g->board.bitboards[bitboardIndex(bySide, PAWN)];
    Bitboard knights = g->board.bitboards[bitboardIndex(bySide, KNIGHT)];
    Bitboard kings   = g->board.bitboards[bitboardIndex(bySide, KING)];
    Bitboard rooks   = g->board.bitboards[bitboardIndex(bySide, ROOK)];
    Bitboard bishops = g->board.bitboards[bitboardIndex(bySide, BISHOP)];
    Bitboard queens  = g->board.bitboards[bitboardIndex(bySide, QUEEN)];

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


static Bitboard rookAttacks(Square sq, Bitboard occupancy) {
    int rookOffsets[4][2] = {
        {1, 0}, {-1, 0},
        {0, 1}, {0, -1}
    };

    int rank = sq / 8;
    int file = sq % 8;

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

            if ((occupancy & step)) {
                break;
            }

            newRank += rookOffsets[i][0];
            newFile += rookOffsets[i][1];
        }
    }

    return attacks;
}


static Bitboard bishopAttacks(Square sq, Bitboard occupancy) {
    int bishopOffsets[4][2] = {
        {1,  1}, {-1, -1},
        {1, -1}, {-1,  1}
    };

    int rank = sq / 8;
    int file = sq % 8;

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


bool inCheckBB(const Game *g, Color side) {
    Bitboard kingBB = g->board.bitboards[bitboardIndex(side, KING)];

    Square targetSq = getLSB(kingBB);

    return isSquareAttackedBB(g, targetSq, flipColor(side));
}