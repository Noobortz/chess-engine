#include "move_gen.h"
#include "game.h"
#include "move.h"
#include "attack.h"
#include "bitboard.h"

static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount);

static void generateSlidingMoves(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type);
static void generateJumpMoves(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type);
static void generateCastlingMoves(const Game *g, Move moveList[], int *moveCount, Color side);

static void generatePawnMoves(const Game *g, Move moveList[], int *moveCount, Color side);
static void addPromotionMoves(Move moveList[], int *moveCount, Color side, Square from, Square to, Piece captured);


void generateMoves(Game *g, Move moveList[], int *moveCount) {
    Move pseudoMoveList[MAX_MOVE_COUNT];
    int pseudoMoveCount = 0;

    Color side = g->turn;

    generatePawnMoves(g, pseudoMoveList, &pseudoMoveCount, side);

    generateSlidingMoves(g, pseudoMoveList, &pseudoMoveCount, side, ROOK);
    generateSlidingMoves(g, pseudoMoveList, &pseudoMoveCount, side, BISHOP);
    generateSlidingMoves(g, pseudoMoveList, &pseudoMoveCount, side, QUEEN);

    generateJumpMoves(g, pseudoMoveList, &pseudoMoveCount, side, KNIGHT);
    generateJumpMoves(g, pseudoMoveList, &pseudoMoveCount, side, KING);

    generateCastlingMoves(g, pseudoMoveList, &pseudoMoveCount, side);

    *moveCount = filterMoves(g, moveList, pseudoMoveList, pseudoMoveCount);
}


static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount) {
    int moveCount = 0;
    Color side = g->turn;

    for (int i = 0; i < pseudoMoveCount; i++) {
        const Move *m = &pseudoMoveList[i];
        makeMove(g, m);

        if (!inCheck(g, side)) {
            moveList[moveCount++] = *m;
        }

        unmakeMove(g);
    }

    return moveCount;
}


static void generateSlidingMoves(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type) {
    Bitboard occ = g->board.occupancies[BOTH];
    Bitboard ownOcc = g->board.occupancies[side];

    Bitboard pieces = g->board.bitboards[bitboardIndex(side, type)];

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
            Piece targetPiece = g->board.board[targetSq];

            Move m = {getPiece(side, type), sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateJumpMoves(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type) {
    Bitboard ownOcc = g->board.occupancies[side];
    Bitboard pieces = g->board.bitboards[bitboardIndex(side, type)];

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
            Piece targetPiece = g->board.board[targetSq];

            Move m = {getPiece(side, type), sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateCastlingMoves(const Game *g, Move moveList[], int *moveCount, Color side) {
    Piece piece = getPiece(side, KING);
    Square sq = getLSB(g->board.bitboards[bitboardIndex(side, KING)]);

    if (side == WHITE) {
        if ((g->castling & CASTLE_WK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f1) | (1ULL << g1))) &&
                !isSquareAttacked(g, e1, flipColor(side)) &&
                !isSquareAttacked(g, f1, flipColor(side)) &&
                !isSquareAttacked(g, g1, flipColor(side))
                ) {
                    Move m = {piece, sq, g1, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_WQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b1) | (1ULL << c1) | (1ULL << d1))) &&
                !isSquareAttacked(g, e1, flipColor(side)) &&
                !isSquareAttacked(g, b1, flipColor(side)) &&
                !isSquareAttacked(g, c1, flipColor(side)) &&
                !isSquareAttacked(g, d1, flipColor(side))
            ) {
                Move m = {piece, sq, c1, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    } else if (g->turn == BLACK) {
        if ((g->castling & CASTLE_BK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f8) | (1ULL << g8))) &&
                !isSquareAttacked(g, e8, flipColor(side)) &&
                !isSquareAttacked(g, f8, flipColor(side)) &&
                !isSquareAttacked(g, g8, flipColor(side))
                ) {
                    Move m = {piece, sq, g8, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_BQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b8) | (1ULL << c8) | (1ULL << d8))) &&
                !isSquareAttacked(g, e8, flipColor(side)) &&
                !isSquareAttacked(g, b8, flipColor(side)) &&
                !isSquareAttacked(g, c8, flipColor(side)) &&
                !isSquareAttacked(g, d8, flipColor(side))
            ) {
                Move m = {piece, sq, c8, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    }
}


static void generatePawnMoves(const Game *g, Move moveList[], int *moveCount, Color side) {
    Bitboard occ = g->board.occupancies[BOTH];
    Bitboard oppOcc = g->board.occupancies[flipColor(side)];

    Piece piece = getPiece(side, PAWN);

    Bitboard pieces = g->board.bitboards[bitboardIndex(side, PAWN)];

    int startRank = (side == WHITE) ? 1 : 6;
    int promoRank = (side == WHITE) ? 6 : 1;

    int forwardOffset = (side == WHITE) ? +8 : -8;

    Square enPasSquare = g->enPassantSq;

    while (pieces) {
        Square sq = popLSB(&pieces);
        int rank = sq / 8;

        if (rank > 0 && rank < 7) {
            Square forwardSq = sq + forwardOffset;

            if (!(occ & (1ULL << forwardSq))) {
                if (rank == promoRank) {
                    addPromotionMoves(moveList, moveCount, side, sq, forwardSq, EMPTY);
                } else {
                    Move singlePush = {piece, sq, forwardSq, EMPTY, EMPTY, FLAG_NONE};
                    moveList[(*moveCount)++] = singlePush;

                    Square doubleSq = forwardSq + forwardOffset;

                    if (rank == startRank && !(occ & (1ULL << doubleSq))) {
                        Move doublePush = {piece, sq, doubleSq, EMPTY, EMPTY, FLAG_DOUBLE_PAWN};
                        moveList[(*moveCount)++] = doublePush;
                    }
                }
            }
        }

        Bitboard attacks = pawnAttacks[side][sq];

        while (attacks) {
            Square attackSq = popLSB(&attacks);

            if (
                enPasSquare != NO_SQUARE && 
                attackSq == enPasSquare
            ) {
                Piece capturedPawn = getPiece(flipColor(side), PAWN);

                Move m = {piece, sq, attackSq, capturedPawn, EMPTY, FLAG_ENPASSANT};
                moveList[(*moveCount)++] = m;

                continue;
            }

            if (oppOcc & (1ULL << attackSq)) {
                Piece captured = g->board.board[attackSq];

                if (rank == promoRank) {
                    addPromotionMoves(moveList, moveCount, side, sq, attackSq, captured);
                } else {
                    Move m = {piece, sq, attackSq, captured, EMPTY, FLAG_NONE};
                    moveList[(*moveCount)++] = m;
                }
            }
        }
    }
}


static void addPromotionMoves(Move moveList[], int *moveCount, Color side, Square from, Square to, Piece captured) {
    Piece piece = getPiece(side, PAWN);

    static const PieceType promoPieceType[4] = {
        KNIGHT, BISHOP, ROOK, QUEEN
    };

    for (int i = 0; i < 4; i++) {
        Move m = {piece, from, to, captured, getPiece(side, promoPieceType[i]), FLAG_PROMOTION};
        moveList[(*moveCount)++] = m;
    }
}