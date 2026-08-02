#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "board/zobrist.h"
#include "board/types.h"

static const uint64_t INCREMENT = 0x9E3779B97F4A7C15ULL;
static const uint64_t MIX_CONST_1 = 0xBF58476D1CE4E5B9ULL;
static const uint64_t MIX_CONST_2 = 0x94D049BB133111EBULL;

static uint64_t rngState;

static uint64_t nextRandom(void);
static void generatePieceKeys(void);
static void generateSideKey(void);
static void generateCastleKeys(void);
static void generateEPKeys(void);

void initZobrist(void) {
    rngState = 0x123456789ABCDEF0ULL;

    generatePieceKeys();
    generateSideKey();
    generateCastleKeys();
    generateEPKeys();
}

static void generatePieceKeys(void) {
    for (PieceColor color = WHITE; color <= BLACK; color++) {
        for (PieceType type = PAWN; type <= KING; type++) {
            for (Square sq = a1; sq <= h8; sq++) {
                pieceKeys[color][type][sq] = nextRandom();
            }
        }
    }
}

static void generateSideKey(void) {
    sideKey = nextRandom();
}

static void generateCastleKeys(void) {
    for (int i = 0; i < CASTLE_RIGHTS_NB; i++) {
        castleKeys[i] = nextRandom();
    }
}

static void generateEPKeys(void) {
    for (int file = 0; file < FILE_NB; file++) {
        epKeys[file] = nextRandom();
    }
}

static uint64_t nextRandom(void) {
    rngState += INCREMENT;

    uint64_t z = rngState;

    z = (z ^ (z >> 30)) * MIX_CONST_1;
    z = (z ^ (z >> 27)) * MIX_CONST_2;
    z = (z ^ (z >> 31));

    return z;
}

