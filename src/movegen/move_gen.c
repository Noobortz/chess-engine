#include "movegen/move_gen.h"
#include "position/game.h"
#include "position/move.h"
#include "movegen/attack.h"
#include "util/bit_funcs.h"

//-------------------------------------------------

static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount);

static void generatePawn  (const Game *g, Move moveList[], int *moveCount, PieceColor side);
static void generateKnight(const Game *g, Move moveList[], int *moveCount, PieceColor side);
static void generateBishop(const Game *g, Move moveList[], int *moveCount, PieceColor side);
static void generateRook  (const Game *g, Move moveList[], int *moveCount, PieceColor side);
static void generateQueen (const Game *g, Move moveList[], int *moveCount, PieceColor side);
static void generateKing  (const Game *g, Move moveList[], int *moveCount, PieceColor side);

static void generateSliding (const Game *g, Move moveList[], int *moveCount, PieceColor side, PieceType type);
static void generateJump    (const Game *g, Move moveList[], int *moveCount, PieceColor side, PieceType type);
static void generateCastling(const Game *g, Move moveList[], int *moveCount, PieceColor side);

static void addPromotion(Move moveList[], int *moveCount, PieceColor side, Square from, Square to, Piece captured);

//-------------------------------------------------

int generateMoves(Game *g, Move moveList[]) {
    int moveCount = 0;

    Move pseudoMoveList[MAX_MOVE_COUNT];
    int pseudoMoveCount = 0;

    PieceColor side = g->sideToMove;

    generatePawn  (g, pseudoMoveList, &pseudoMoveCount, side);
    generateKnight(g, pseudoMoveList, &pseudoMoveCount, side);
    generateBishop(g, pseudoMoveList, &pseudoMoveCount, side);
    generateRook  (g, pseudoMoveList, &pseudoMoveCount, side);
    generateQueen (g, pseudoMoveList, &pseudoMoveCount, side);
    generateKing  (g, pseudoMoveList, &pseudoMoveCount, side);

    generateCastling(g, pseudoMoveList, &pseudoMoveCount, side);

    moveCount = filterMoves(g, moveList, pseudoMoveList, pseudoMoveCount);

    return moveCount;
}


static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount) {
    int moveCount = 0;

    for (int i = 0; i < pseudoMoveCount; i++) {
        Move m = pseudoMoveList[i];
        makeMove(g, m);

        if (!inCheck(g, flipColor(g->sideToMove))) {
            moveList[moveCount++] = m;
        }

        unmakeMove(g);
    }

    return moveCount;
}


static void generateKnight(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    generateJump(g, moveList, moveCount, side, KNIGHT);
}


static void generateBishop(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    generateSliding(g, moveList, moveCount, side, BISHOP);
}


static void generateRook(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    generateSliding(g, moveList, moveCount, side, ROOK);
}


static void generateQueen(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    generateSliding(g, moveList, moveCount, side, QUEEN);
}


static void generateKing(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    generateJump(g, moveList, moveCount, side, KING);
}


static void generateJump(const Game *g, Move moveList[], int *moveCount, PieceColor side, PieceType type) {
    Bitboard ownOcc = g->board.occupancies[side];
    Bitboard pieces = g->board.bitboards[side][type];

    Piece p = (Piece){side, type};

    while (pieces) {
        Bitboard attacks = 0ULL;
        Square sq = popLSB(&pieces);

        switch (type) {
            case KNIGHT: {
                attacks = knightAttacks[sq];
                break;
            }

            case KING: {
                attacks = kingAttacks[sq];
                break;
            }

            default: {
                return;
            }
        }

        attacks &= ~ownOcc;

        while (attacks) {
            Square targetSq = popLSB(&attacks);
            Piece targetPiece = getPiece(&g->board, targetSq);

            if (targetPiece.type == KING) {
                continue;
            }

            Move m = {
                .piece     = p, 
                .from      = sq, 
                .to        = targetSq, 
                .captured  = targetPiece, 
                .promotion = NO_PIECE, 
                .flags     = (!isSamePiece(targetPiece, NO_PIECE)) ? FLAG_CAPTURE : NO_FLAG
            };

            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateSliding(const Game *g, Move moveList[], int *moveCount, PieceColor side, PieceType type) {
    Piece p = (Piece){side, type};

    Bitboard occ = g->board.occupancies[BOTH];
    Bitboard ownOcc = g->board.occupancies[side];

    Bitboard pieces = g->board.bitboards[side][type];

    while (pieces) {
        Bitboard attacks = 0ULL;
        Square sq = popLSB(&pieces);

        switch (type) {
            case ROOK: {
                attacks = rookAttacks(sq, occ);
                break;
            } 

            case BISHOP: {
                attacks = bishopAttacks(sq, occ);
                break;
            } 
            
            case QUEEN: {
                attacks = rookAttacks(sq, occ) | bishopAttacks(sq, occ);
                break;
            } 
            
            default: {
                return;
            }
        }

        attacks &= ~ownOcc;

        while (attacks) {
            Square targetSq = popLSB(&attacks);
            Piece targetPiece = getPiece(&g->board, targetSq);

            if (targetPiece.type == KING) {
                continue;
            }

            Move m = {
                .piece     = p, 
                .from      = sq, 
                .to        = targetSq, 
                .captured  = targetPiece, 
                .promotion = NO_PIECE, 
                .flags     = (!isSamePiece(targetPiece, NO_PIECE)) ? FLAG_CAPTURE : NO_FLAG
            };

            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateCastling(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    Piece p = (Piece){side, KING};
    Square sq = getLSB(g->board.bitboards[side][KING]);

    if (side == WHITE) {
        if ((g->castleRights & CASTLE_WK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f1) | (1ULL << g1))) &&
                !isSquareAttacked(g, e1, flipColor(side)) &&
                !isSquareAttacked(g, f1, flipColor(side)) &&
                !isSquareAttacked(g, g1, flipColor(side))
            ) {
                Move m = {
                    .piece     = p, 
                    .from      = sq, 
                    .to        = g1, 
                    .captured  = NO_PIECE, 
                    .promotion = NO_PIECE, 
                    .flags     = FLAG_CASTLE
                };

                moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castleRights & CASTLE_WQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b1) | (1ULL << c1) | (1ULL << d1))) &&
                !isSquareAttacked(g, e1, flipColor(side)) &&
                !isSquareAttacked(g, d1, flipColor(side)) &&
                !isSquareAttacked(g, c1, flipColor(side))
            ) {
                Move m = {
                    .piece     = p, 
                    .from      = sq, 
                    .to        = c1, 
                    .captured  = NO_PIECE, 
                    .promotion = NO_PIECE, 
                    .flags     = FLAG_CASTLE
                };

                moveList[(*moveCount)++] = m;
            }
        }
    } else if (g->sideToMove == BLACK) {
        if ((g->castleRights & CASTLE_BK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f8) | (1ULL << g8))) &&
                !isSquareAttacked(g, e8, flipColor(side)) &&
                !isSquareAttacked(g, f8, flipColor(side)) &&
                !isSquareAttacked(g, g8, flipColor(side))
            ) {
                Move m = {
                    .piece     = p, 
                    .from      = sq, 
                    .to        = g8, 
                    .captured  = NO_PIECE, 
                    .promotion = NO_PIECE, 
                    .flags     = FLAG_CASTLE
                };
                
                moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castleRights & CASTLE_BQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b8) | (1ULL << c8) | (1ULL << d8))) &&
                !isSquareAttacked(g, e8, flipColor(side)) &&
                !isSquareAttacked(g, d8, flipColor(side)) &&
                !isSquareAttacked(g, c8, flipColor(side))
            ) {
                Move m = {
                    .piece     = p, 
                    .from      = sq, 
                    .to        = c8, 
                    .captured  = NO_PIECE, 
                    .promotion = NO_PIECE, 
                    .flags     = FLAG_CASTLE
                };

                moveList[(*moveCount)++] = m;
            }
        }
    }
}


static void generatePawn(const Game *g, Move moveList[], int *moveCount, PieceColor side) {
    Bitboard occ = g->board.occupancies[BOTH];
    Bitboard oppOcc = g->board.occupancies[flipColor(side)];

    Piece p = (Piece){side, PAWN};

    Bitboard pieces = g->board.bitboards[side][PAWN];

    int startRank = (side == WHITE) ? 1 : 6;
    int promoRank = (side == WHITE) ? 6 : 1;

    int forwardOffset = (side == WHITE) ? +8 : -8;

    Square enPassantSq = g->enPassantSq;

    while (pieces) {
        Square sq = popLSB(&pieces);
        int rank = rankOf(sq);

        if (rank > 0 && rank < 7) {
            Square forwardSq = sq + forwardOffset;

            if (!(occ & (1ULL << forwardSq))) {
                if (rank == promoRank) {
                    addPromotion(moveList, moveCount, side, sq, forwardSq, NO_PIECE);
                } else {
                    Move singlePush = {
                        .piece     = p, 
                        .from      = sq, 
                        .to        = forwardSq, 
                        .captured  = NO_PIECE, 
                        .promotion = NO_PIECE, 
                        .flags     = NO_FLAG
                    };

                    moveList[(*moveCount)++] = singlePush;

                    Square doubleSq = forwardSq + forwardOffset;

                    if (rank == startRank && !(occ & (1ULL << doubleSq))) {
                        Move doublePush = {
                            .piece     = p, 
                            .from      = sq, 
                            .to        = doubleSq, 
                            .captured  = NO_PIECE, 
                            .promotion = NO_PIECE, 
                            .flags     = FLAG_DOUBLE_PUSH
                        };

                        moveList[(*moveCount)++] = doublePush;
                    }
                }
            }
        }

        Bitboard attacks = pawnAttacks[side][sq];

        while (attacks) {
            Square attackSq = popLSB(&attacks);

            if (
                enPassantSq != NO_SQUARE && 
                attackSq == enPassantSq
            ) {
                Piece capturedPawn = (Piece){flipColor(side), PAWN};

                Move m = {
                    .piece     = p, 
                    .from      = sq, 
                    .to        = attackSq, 
                    .captured  = capturedPawn, 
                    .promotion = NO_PIECE, 
                    .flags     = FLAG_CAPTURE | FLAG_EN_PASSANT
                };

                moveList[(*moveCount)++] = m;

                continue;
            }

            if (oppOcc & (1ULL << attackSq)) {
                Piece captured = getPiece(&g->board, attackSq);

                if (captured.type == KING) {
                    continue;
                }

                if (rank == promoRank) {
                    addPromotion(moveList, moveCount, side, sq, attackSq, captured);
                } else {
                    Move m = {
                        .piece     = p, 
                        .from      = sq, 
                        .to        = attackSq, 
                        .captured  = captured, 
                        .promotion = NO_PIECE, 
                        .flags     = FLAG_CAPTURE
                    };

                    moveList[(*moveCount)++] = m;
                }
            }
        }
    }
}


static void addPromotion(Move moveList[], int *moveCount, PieceColor side, Square from, Square to, Piece captured) {
    Piece p = (Piece){side, PAWN};

    static const PieceType promoPieceType[4] = {
        QUEEN, ROOK, BISHOP, KNIGHT
    };

    for (int i = 0; i < 4; i++) {
        Move m = {
            .piece     = p, 
            .from      = from, 
            .to        = to, 
            .captured  = captured, 
            .promotion = (Piece){side, promoPieceType[i]}, 
            .flags     = (!isSamePiece(captured, NO_PIECE)) ? FLAG_CAPTURE | FLAG_PROMOTION : FLAG_PROMOTION
        };
        
        moveList[(*moveCount)++] = m;
    }
}