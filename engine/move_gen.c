#include "move_gen.h"
#include "game.h"
#include "move.h"
#include "attack.h"
#include "bitboard.h"

static void filterMoves(Game *g, Move moveList[], int *moveCount, const Move pseudoMoveList[], int pseudoMoveCount);

static void generateKnight(const Game *g, Move moveList[], int *moveCount, Color side);
static void generateKing  (const Game *g, Move moveList[], int *moveCount, Color side);
static void generateRook  (const Game *g, Move moveList[], int *moveCount, Color side);
static void generateBishop(const Game *g, Move moveList[], int *moveCount, Color side);
static void generateQueen (const Game *g, Move moveList[], int *moveCount, Color side);
static void generatePawn  (const Game *g, Move moveList[], int *moveCount, Color side);

static void generateSliding(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type);
static void generateJump(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type);
static void generateCastling(const Game *g, Move moveList[], int *moveCount, Color side);

static void addPromotion(Move moveList[], int *moveCount, Color side, Square from, Square to, Piece captured);


void generateMoves(Game *g, Move moveList[], int *moveCount) {
    Move pseudoMoveList[MAX_MOVE_COUNT];
    int pseudoMoveCount = 0;

    Color side = g->turn;

    generateKnight(g, pseudoMoveList, &pseudoMoveCount, side);
    generateKing  (g, pseudoMoveList, &pseudoMoveCount, side);
    generateRook  (g, pseudoMoveList, &pseudoMoveCount, side);
    generateBishop(g, pseudoMoveList, &pseudoMoveCount, side);
    generateQueen (g, pseudoMoveList, &pseudoMoveCount, side);
    generatePawn  (g, pseudoMoveList, &pseudoMoveCount, side);

    generateCastling(g, pseudoMoveList, &pseudoMoveCount, side);

    filterMoves(g, moveList, moveCount, pseudoMoveList, pseudoMoveCount);
}


static void filterMoves(Game *g, Move moveList[], int *moveCount, const Move pseudoMoveList[], int pseudoMoveCount) {
    Color side = g->turn;

    for (int i = 0; i < pseudoMoveCount; i++) {
        const Move *m = &pseudoMoveList[i];
        makeMove(g, m);

        if (!inCheck(g, side)) {
            moveList[(*moveCount)++] = *m;
        }

        unmakeMove(g);
    }
}


static void generateKnight(const Game *g, Move moveList[], int *moveCount, Color side) {
    generateJump(g, moveList, moveCount, side, KNIGHT);
}


static void generateKing(const Game *g, Move moveList[], int *moveCount, Color side) {
    generateJump(g, moveList, moveCount, side, KING);
}


static void generateRook(const Game *g, Move moveList[], int *moveCount, Color side) {
    generateSliding(g, moveList, moveCount, side, ROOK);
}


static void generateBishop(const Game *g, Move moveList[], int *moveCount, Color side) {
    generateSliding(g, moveList, moveCount, side, BISHOP);
}


static void generateQueen(const Game *g, Move moveList[], int *moveCount, Color side) {
    generateSliding(g, moveList, moveCount, side, QUEEN);
}


static void generateJump(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type) {
    Bitboard ownOcc = g->board.occupancies[side];
    Bitboard pieces = g->board.bitboards[side][type];

    Piece p = (Piece){type, side};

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

            Move m = {p, sq, targetSq, targetPiece, NO_PIECE, FLAG_NONE};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateCastling(const Game *g, Move moveList[], int *moveCount, Color side) {
    Piece p = (Piece){KING, side};
    Square sq = getLSB(g->board.bitboards[side][KING]);

    if (side == WHITE) {
        if ((g->castling & CASTLE_WK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f1) | (1ULL << g1))) &&
                !isSquareAttacked(g, e1, flipColor(side)) &&
                !isSquareAttacked(g, f1, flipColor(side)) &&
                !isSquareAttacked(g, g1, flipColor(side))
                ) {
                    Move m = {p, sq, g1, NO_PIECE, NO_PIECE, FLAG_CASTLE};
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
                Move m = {p, sq, c1, NO_PIECE, NO_PIECE, FLAG_CASTLE};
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
                    Move m = {p, sq, g8, NO_PIECE, NO_PIECE, FLAG_CASTLE};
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
                Move m = {p, sq, c8, NO_PIECE, NO_PIECE, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    }
}


static void generateSliding(const Game *g, Move moveList[], int *moveCount, Color side, PieceType type) {
    Piece p = (Piece){type, side};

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
            Piece targetPiece = g->board.board[targetSq];

            Move m = {p, sq, targetSq, targetPiece, NO_PIECE, FLAG_NONE};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void generatePawn(const Game *g, Move moveList[], int *moveCount, Color side) {
    Bitboard occ = g->board.occupancies[BOTH];
    Bitboard oppOcc = g->board.occupancies[flipColor(side)];

    Piece p = (Piece){PAWN, side};

    Bitboard pieces = g->board.bitboards[side][PAWN];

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
                    addPromotion(moveList, moveCount, side, sq, forwardSq, NO_PIECE);
                } else {
                    Move singlePush = {p, sq, forwardSq, NO_PIECE, NO_PIECE, FLAG_NONE};
                    moveList[(*moveCount)++] = singlePush;

                    Square doubleSq = forwardSq + forwardOffset;

                    if (rank == startRank && !(occ & (1ULL << doubleSq))) {
                        Move doublePush = {p, sq, doubleSq, NO_PIECE, NO_PIECE, FLAG_DOUBLE_PAWN};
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
                Piece capturedPawn = (Piece){PAWN, flipColor(side)};

                Move m = {p, sq, attackSq, capturedPawn, NO_PIECE, FLAG_ENPASSANT};
                moveList[(*moveCount)++] = m;

                continue;
            }

            if (oppOcc & (1ULL << attackSq)) {
                Piece captured = g->board.board[attackSq];

                if (rank == promoRank) {
                    addPromotion(moveList, moveCount, side, sq, attackSq, captured);
                } else {
                    Move m = {p, sq, attackSq, captured, NO_PIECE, FLAG_NONE};
                    moveList[(*moveCount)++] = m;
                }
            }
        }
    }
}


static void addPromotion(Move moveList[], int *moveCount, Color side, Square from, Square to, Piece captured) {
    Piece p = (Piece){PAWN, side};

    static const PieceType promoPieceType[4] = {
        KNIGHT, BISHOP, ROOK, QUEEN
    };

    for (int i = 0; i < 4; i++) {
        Move m = {p, from, to, captured, (Piece){promoPieceType[i], side}, FLAG_PROMOTION};
        moveList[(*moveCount)++] = m;
    }
}