#include "search/evaluation.h"
#include "position/board.h"
#include "util/bit_funcs.h"
#include "position/game.h"
#include "position/piece.h"
#include "position/types.h"

#include "debug/debug_funcs.h"

// Evaluation constants --------------------------
enum {
    MOBILITY_WEIGHT = 1,

    MAX_PHASE = 24,

    /*KNIGHT_DEVELOPMENT_BONUS = 10,
    BISHOP_DEVELOPMENT_BONUS = 10,*/

    BISHOP_PAIR_BONUS = 10,

    DOUBLED_PAWN_PENALTY  = 10,
    ISOLATED_PAWN_PENALTY = 15,

    KING_ATTACKED_PENALTY = 10,
};

enum {
    FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H
};

enum {
    RANK_1, 
    RANK_2, 
    RANK_3, 
    RANK_4, 
    RANK_5, 
    RANK_6, 
    RANK_7, 
    RANK_8
};

// Evaluation tables -----------------------------

static const int PieceValue[PIECE_TYPE_COUNT] = {
    [PAWN]   = 100,
    [KNIGHT] = 320,
    [BISHOP] = 330,
    [ROOK]   = 500,
    [QUEEN]  = 900,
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

static const int PhaseScore[PIECE_TYPE_COUNT] = {
    [PAWN]   = 0,
    [KNIGHT] = 1,
    [BISHOP] = 1,
    [ROOK]   = 2,
    [QUEEN]  = 4,
    [KING]   = 0,
};

static const Bitboard FileMasks[8] = {
    [FILE_A] = 0x0101010101010101ULL,
    [FILE_B] = 0x0202020202020202ULL,
    [FILE_C] = 0x0404040404040404ULL,
    [FILE_D] = 0x0808080808080808ULL,
    [FILE_E] = 0x1010101010101010ULL,
    [FILE_F] = 0x2020202020202020ULL,
    [FILE_G] = 0x4040404040404040ULL,
    [FILE_H] = 0x8080808080808080ULL
};

static const Bitboard RankMasks[8] = {
    [RANK_1] = 0x00000000000000FFULL,
    [RANK_2] = 0x000000000000FF00ULL,
    [RANK_3] = 0x0000000000FF0000ULL,
    [RANK_4] = 0x00000000FF000000ULL,
    [RANK_5] = 0x000000FF00000000ULL,
    [RANK_6] = 0x0000FF0000000000ULL,
    [RANK_7] = 0x00FF000000000000ULL,
    [RANK_8] = 0xFF00000000000000ULL
};

static const int PassedPawnBonus[8] = {
    0, 
    10, 
    15, 
    20, 
    30, 
    45, 
    70, 
    0
};

static const int PawnShieldBonus[7] = {
    10,
    10,
     8,
     6,
     4,
     2,
     0
};

static const int OpenFileDistanceScore[8] = {
    30, 20, 10, 5, 3, 2, 1, 0
};


// Evaluation function prototypes -------------------------------

static int evaluateMaterial(const Board *b);

static int evaluatePST(const Board *b);
static inline Square mirrorSq(Square sq);
static inline int getPhase(const Board *b);
static int evaluateMobility(Game *g);

static int evaluateBishopPairBonus(const Board *b);

static int evaluatePawnStructure(const Board *b);
static Bitboard getPassedPawnMask(int pawnFile, int pawnRank, PieceColor side);

static int evaluateKingSafety(const Game *g);
static int evaluatePawnShield(const Board *b);
static int evaluateKingZoneAttack(const Game *g);
static int evaluateOpenFileSafety(const Board *b);


// Main evaluation -------------------------------

int evaluate(Game *g) {
    int score = 0;

    score += evaluateMaterial(&g->board);

    score += evaluatePST(&g->board);

    score += evaluateMobility(g);

    score += evaluateBishopPairBonus(&g->board);

    score += evaluatePawnStructure(&g->board);

    score += evaluateKingSafety(g);

    return (g->sideToMove == WHITE) ? score : -score;
}

// Evaluation functions --------------------------

// Material
static int evaluateMaterial(const Board *b) {
    int materialScore = 0;

    // -----------------------------------------------

    for (PieceType type = PAWN; type <= QUEEN; type++) {
        int whitePieceCount = countBit(b->Bitboards[WHITE][type]);
        materialScore += whitePieceCount * PieceValue[type];

        // -----------------------------------------------

        int blackPieceCount = countBit(b->Bitboards[BLACK][type]);
        materialScore -= blackPieceCount * PieceValue[type];
    }

    // -----------------------------------------------

    return materialScore;
}


// Piece-square table
static int evaluatePST(const Board *b) {
    int mgScore = 0;
    int egScore = 0;
    int phase = getPhase(b);

    // -----------------------------------------------

    for (PieceType type = PAWN; type <= KING; type++) {
        Bitboard whitePieceBB = b->Bitboards[WHITE][type];

        while (whitePieceBB) {
            Square sq = popLSB(&whitePieceBB);

            mgScore += PieceSquareTableMG[type][sq];
            egScore += PieceSquareTableEG[type][sq];
        }

        // -----------------------------------------------

        Bitboard blackPieceBB = b->Bitboards[BLACK][type];

        while (blackPieceBB) {
            Square sq = mirrorSq(popLSB(&blackPieceBB));

            mgScore -= PieceSquareTableMG[type][sq];
            egScore -= PieceSquareTableEG[type][sq];
        }
    }

    // -----------------------------------------------

    return (mgScore * phase + egScore * (MAX_PHASE - phase)) / MAX_PHASE;
}


static inline Square mirrorSq(Square sq) {
    return getSq(fileOf(sq), 7 - rankOf(sq));
}


static inline int getPhase(const Board *b) {
    int phase = 0;

    // -----------------------------------------------

    for (PieceColor color = WHITE; color <= BLACK; color++) {
        for (PieceType type = PAWN; type <= KING; type++) {
            int pieceCount = countBit(b->Bitboards[color][type]);
            phase += PhaseScore[type] * pieceCount;
        }
    }

    // -----------------------------------------------

    if (phase > MAX_PHASE)
        phase = MAX_PHASE;

    return phase;
}


// Mobility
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


// Bishop pair bonus
static int evaluateBishopPairBonus(const Board *b) {
    int bishopPairBonus = 0;

    // -----------------------------------------------

    if (countBit(b->Bitboards[WHITE][BISHOP]) >= 2) {
        bishopPairBonus += BISHOP_PAIR_BONUS;
    }

    // -----------------------------------------------

    if (countBit(b->Bitboards[BLACK][BISHOP]) >= 2) {
        bishopPairBonus -= BISHOP_PAIR_BONUS;
    }

    // -----------------------------------------------

    return bishopPairBonus;
}


// Pawn structure
static int evaluatePawnStructure(const Board *b) {
    int pawnStructBonus = 0;

    Bitboard whitePawns = b->Bitboards[WHITE][PAWN];
    Bitboard blackPawns = b->Bitboards[BLACK][PAWN];

    // Double pawn -----------------------------------

    for (int file = FILE_A; file <= FILE_H; file++) {
        int whiteCount = countBit(whitePawns & FileMasks[file]);

        if (whiteCount >= 2) {
            pawnStructBonus -= DOUBLED_PAWN_PENALTY * (whiteCount - 1);
        }

        // -----------------------------------------------

        int blackCount = countBit(blackPawns & FileMasks[file]);

        if (blackCount >= 2) {
            pawnStructBonus += DOUBLED_PAWN_PENALTY * (blackCount - 1);
        }
    }

    // Isolated pawn ---------------------------------

    for (int file = FILE_A; file <= FILE_H; file++) {
        int whiteCount = countBit(whitePawns & FileMasks[file]);
        int blackCount = countBit(blackPawns & FileMasks[file]);

        bool whiteIsolated;
        bool blackIsolated;

        // -----------------------------------------------

        if (file == FILE_A) {
            whiteIsolated = !(whitePawns & FileMasks[FILE_B]);
            blackIsolated = !(blackPawns & FileMasks[FILE_B]);
        } else if (file == FILE_H) {
            whiteIsolated = !(whitePawns & FileMasks[FILE_G]);
            blackIsolated = !(blackPawns & FileMasks[FILE_G]);
        } else {
            whiteIsolated = !(whitePawns & FileMasks[file - 1]) && !(whitePawns & FileMasks[file + 1]);
            blackIsolated = !(blackPawns & FileMasks[file - 1]) && !(blackPawns & FileMasks[file + 1]);
        }

        // -----------------------------------------------

        if (whiteIsolated) {
            pawnStructBonus -= ISOLATED_PAWN_PENALTY * whiteCount;
        }

        if (blackIsolated) {
            pawnStructBonus += ISOLATED_PAWN_PENALTY * blackCount;
        }
    }

    // Passed pawn -----------------------------------

    Bitboard whitePawnsBB = whitePawns;

    while (whitePawnsBB) {
        Square sq = popLSB(&whitePawnsBB);

        int pawnFile = fileOf(sq);
        int pawnRank = rankOf(sq);

        Bitboard passedMask = getPassedPawnMask(pawnFile, pawnRank, WHITE);

        if (!(blackPawns & passedMask)) {
            pawnStructBonus += PassedPawnBonus[pawnRank];
        }
    }

    // -----------------------------------------------

    Bitboard blackPawnsBB = blackPawns;

    while (blackPawnsBB) {
        Square sq = popLSB(&blackPawnsBB);

        int pawnFile = fileOf(sq);
        int pawnRank = rankOf(sq);

        Bitboard passedMask = getPassedPawnMask(pawnFile, pawnRank, BLACK);

        if (!(whitePawns & passedMask)) {
            pawnStructBonus -= PassedPawnBonus[7 - pawnRank];
        }
    }

    // -----------------------------------------------*/

    return pawnStructBonus;
}


static Bitboard getPassedPawnMask(int pawnFile, int pawnRank, PieceColor side) {
    Bitboard threeFiles = FileMasks[pawnFile];

    if (pawnFile != FILE_A) {
        threeFiles |= FileMasks[pawnFile - 1];
    }

    if (pawnFile != FILE_H) {
        threeFiles |= FileMasks[pawnFile + 1];
    }

    // -----------------------------------------------

    Bitboard rowsAhead = 0;

    if (side == WHITE) {
        for (int rank = pawnRank + 1; rank <= RANK_8; rank++) {
            rowsAhead |= RankMasks[rank];
        }
    } else {
        for (int rank = pawnRank - 1; rank >= RANK_1; rank--) {
            rowsAhead |= RankMasks[rank];
        }
    }

    // -----------------------------------------------

    return threeFiles & rowsAhead;
}


// King safety
static int evaluateKingSafety(const Game *g) {
    int pawnShieldScore     = evaluatePawnShield(&g->board);
    int kingZoneAttackScore = evaluateKingZoneAttack(g);
    int openFileSafetyScore = evaluateOpenFileSafety(&g->board);

    return pawnShieldScore + kingZoneAttackScore + openFileSafetyScore;
}


static int evaluatePawnShield(const Board *b) {
    int pawnShieldScore = 0;

    // -----------------------------------------------

    Square whiteKingSq = getLSB(b->Bitboards[WHITE][KING]);
    int kingRank = rankOf(whiteKingSq);

    if (kingRank < RANK_8) {
        Bitboard pawnShield = KingAttacks[whiteKingSq] & b->Bitboards[WHITE][PAWN] & RankMasks[kingRank + 1];
        pawnShieldScore += PawnShieldBonus[kingRank] * countBit(pawnShield);
    }

    // -----------------------------------------------

    Square blackKingSq = getLSB(b->Bitboards[BLACK][KING]);
    kingRank = rankOf(blackKingSq);

    if (kingRank > RANK_1) {
        Bitboard pawnShield = KingAttacks[blackKingSq] & b->Bitboards[BLACK][PAWN] & RankMasks[kingRank - 1];
        pawnShieldScore -= PawnShieldBonus[7 - kingRank] * countBit(pawnShield);
    }

    // -----------------------------------------------

    return pawnShieldScore;
}


static int evaluateKingZoneAttack(const Game *g) {
    int kingZoneAttackScore = 0;

    // -----------------------------------------------

    Square whiteKingSq = getLSB(g->board.Bitboards[WHITE][KING]);
    Bitboard whiteKingZone = KingAttacks[whiteKingSq];

    while (whiteKingZone) {
        Square zoneSq = popLSB(&whiteKingZone);

        if (isSquareAttacked(g, zoneSq, BLACK)) {
            kingZoneAttackScore -= KING_ATTACKED_PENALTY;
        }
    }

    // -----------------------------------------------

    Square blackKingSq = getLSB(g->board.Bitboards[BLACK][KING]);
    Bitboard blackKingZone = KingAttacks[blackKingSq];

    while (blackKingZone) {
        Square zoneSq = popLSB(&blackKingZone);

        if (isSquareAttacked(g, zoneSq, WHITE)) {
            kingZoneAttackScore += KING_ATTACKED_PENALTY;
        }
    }

    // -----------------------------------------------

    return kingZoneAttackScore;
}


static int evaluateOpenFileSafety(const Board *b) {
    int openFileSafetyScore = 0;

    // -----------------------------------------------

    Square whiteKingSq = getLSB(b->Bitboards[WHITE][KING]);
    int whiteKingFile = fileOf(whiteKingSq);

    for (int file = FILE_A; file <= FILE_H; file++) {
        if (FileMasks[file] & b->Bitboards[WHITE][PAWN]) {
            continue;
        }

        if (!(FileMasks[file] & (b->Bitboards[BLACK][ROOK] | b->Bitboards[BLACK][QUEEN]))) {
            continue;
        }

        int fileDist = abs(whiteKingFile - file);
        openFileSafetyScore -= OpenFileDistanceScore[fileDist];
    }

    // -----------------------------------------------

    Square blackKingSq = getLSB(b->Bitboards[BLACK][KING]);
    int blackKingFile = fileOf(blackKingSq);

    for (int file = FILE_A; file <= FILE_H; file++) {
        if (FileMasks[file] & b->Bitboards[BLACK][PAWN]) {
            continue;
        }

        if (!(FileMasks[file] & (b->Bitboards[WHITE][ROOK] | b->Bitboards[WHITE][QUEEN]))) {
            continue;
        }

        int fileDist = abs(blackKingFile - file);
        openFileSafetyScore += OpenFileDistanceScore[fileDist];
    }

    // -----------------------------------------------

    return openFileSafetyScore;
}