#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "position/zobrist.h"
#include "position/types.h"
#include "position/game.h"
#include "util/bit_funcs.h"

//-------------------------------------------------

static const ZobristHash INCREMENT = 0x9E3779B97F4A7C15ULL;
static const ZobristHash MIX_CONST_1 = 0xBF58476D1CE4E5B9ULL;
static const ZobristHash MIX_CONST_2 = 0x94D049BB133111EBULL;

ZobristHash pieceKeys[2][6][64];
ZobristHash sideKey;
ZobristHash castleKeys[16];
ZobristHash epKeys[8];

static ZobristHash rngState;
static ZobristHash nextRandom(void);

static void generatePieceKeys(void);
static void generateSideKey(void);
static void generateCastleKeys(void);
static void generateEPKeys(void);

static ZobristHash hashPieces(const Game *g);
static ZobristHash hashSideToMove(const Game *g);
static ZobristHash hashCastlingRights(const Game *g);
static ZobristHash hashEnPassant(const Game *g);

//-------------------------------------------------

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


static ZobristHash nextRandom(void) {
    rngState += INCREMENT;

    ZobristHash z = rngState;

    z = (z ^ (z >> 30)) * MIX_CONST_1;
    z = (z ^ (z >> 27)) * MIX_CONST_2;
    z = (z ^ (z >> 31));

    return z;
}


ZobristHash generateHash(const Game *g) {
    ZobristHash positionHash = 0ULL;

    positionHash ^= hashPieces(g);
    positionHash ^= hashSideToMove(g);
    positionHash ^= hashCastlingRights(g);
    positionHash ^= hashEnPassant(g);

    return positionHash;
}


static ZobristHash hashPieces(const Game *g) {
    ZobristHash hash = 0ULL;

    for (PieceColor color = WHITE; color <= BLACK; color++) {
        for (PieceType type = PAWN; type <= KING; type++) {
            Bitboard tempBB = g->board.bitboards[color][type];

            while (tempBB) {
                Square sq = popLSB(&tempBB);

                hash ^= pieceKeys[color][type][sq];
            }
        }
    }

    return hash;
}


static ZobristHash hashSideToMove(const Game *g) {
    return (g->sideToMove == BLACK) ? sideKey : 0ULL;
}


static ZobristHash hashCastlingRights(const Game *g) {
    return castleKeys[g->castleRights];
}


static ZobristHash hashEnPassant(const Game *g) {
    return (g->enPassantSq != NO_SQUARE) ? epKeys[fileOf(g->enPassantSq)] : 0ULL;
}