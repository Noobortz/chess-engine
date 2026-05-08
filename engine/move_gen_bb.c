#include "move_gen_bb.h"
#include "game.h"
#include "move.h"
#include "attack_bb.h"
#include "bitboard.h"

static int filterMovesBB(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount);

static void generateSlidingMoves(const Game *g, Move moveList[], Color side, PieceType type, int *moveCount);
static void generateJumpMovesBB(const Game *g, Move moveList[], Color side, PieceType type, int *moveCount);
static void generateCastlingMovesBB(const Game *g, Move moveList[], Color side, int *moveCount);


void generateMovesBB(Game *g, Move moveList[], int *moveCount) {
    Move pseudoMoveList[MAX_MOVE_COUNT];
    int pseudoMoveCount = 0;

    Color side = g->turn;

    generateSlidingMoves(g, pseudoMoveList, side, ROOK, &pseudoMoveCount);
    generateSlidingMoves(g, pseudoMoveList, side, BISHOP, &pseudoMoveCount);
    generateSlidingMoves(g, pseudoMoveList, side, QUEEN, &pseudoMoveCount);

    generateJumpMovesBB(g, pseudoMoveList, side, KNIGHT, &pseudoMoveCount);
    generateJumpMovesBB(g, pseudoMoveList, side, KING, &pseudoMoveCount);

    generateCastlingMovesBB(g, pseudoMoveList, side, &pseudoMoveCount);

    *moveCount = filterMovesBB(g, moveList, pseudoMoveList, pseudoMoveCount);
}


static int filterMovesBB(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount) {
    int moveCount = 0;
    Color side = g->turn;

    for (int i = 0; i < pseudoMoveCount; i++) {
        const Move *m = &pseudoMoveList[i];

        makeMove(g, m);

        if (!inCheckBB(g, side)) {
            moveList[moveCount++] = *m;
        }

        unmakeMove(g);
    }

    return moveCount;
}


static void generateSlidingMoves(const Game *g, Move moveList[], Color side, PieceType type, int *moveCount) {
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


static void generateJumpMovesBB(const Game *g, Move moveList[], Color side, PieceType type, int *moveCount) {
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


static void generateCastlingMovesBB(const Game *g, Move moveList[], Color side, int *moveCount) {
    Piece piece = getPiece(side, KING);
    Square sq = getLSB(g->board.bitboards[piece]);

    if (side == WHITE) {
        if ((g->castling & CASTLE_WK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f1) | (1ULL << g1))) &&
                !isSquareAttackedBB(g, e1, flipColor(side)) &&
                !isSquareAttackedBB(g, f1, flipColor(side)) &&
                !isSquareAttackedBB(g, g1, flipColor(side))
                ) {
                    Move m = {piece, sq, g1, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_WQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b1) | (1ULL << c1) | (1ULL << d1))) &&
                !isSquareAttackedBB(g, e1, flipColor(side)) &&
                !isSquareAttackedBB(g, b1, flipColor(side)) &&
                !isSquareAttackedBB(g, c1, flipColor(side)) &&
                !isSquareAttackedBB(g, d1, flipColor(side))
            ) {
                Move m = {piece, sq, c1, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    } else if (g->turn == BLACK) {
        if ((g->castling & CASTLE_BK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f8) | (1ULL << g8))) &&
                !isSquareAttackedBB(g, e8, flipColor(side)) &&
                !isSquareAttackedBB(g, f8, flipColor(side)) &&
                !isSquareAttackedBB(g, g8, flipColor(side))
                ) {
                    Move m = {piece, sq, g8, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_BQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b8) | (1ULL << c8) | (1ULL << d8))) &&
                !isSquareAttackedBB(g, e8, flipColor(side)) &&
                !isSquareAttackedBB(g, b8, flipColor(side)) &&
                !isSquareAttackedBB(g, c8, flipColor(side)) &&
                !isSquareAttackedBB(g, d8, flipColor(side))
            ) {
                Move m = {piece, sq, c8, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    }
}

/**
static void generatePawnMoves(const Game *g, Move moveList[], Square sq, int *moveCount) {
    Piece piece = g->board.board[sq];
    Color side = getColor(piece);

    const int dir = pawnForward[side];

    int startRank = (side == WHITE) ? 1 : 6;
    int rank = sq / 8;

    Square forwardSq = sq + dir;
    if (isOnBoard(forwardSq)) {
        if (g->board.board[forwardSq] == EMPTY) {
            addPawnMove(moveList, moveCount, piece, sq, forwardSq, EMPTY);

            Square doubleSq = forwardSq + dir;
            if (isOnBoard(doubleSq)) {
                if (rank == startRank && g->board.board[doubleSq] == EMPTY) {
                    Move m = {piece, sq, doubleSq, EMPTY, EMPTY, FLAG_DOUBLE_PAWN};
                    moveList[(*moveCount)++] = m;
                }
            }
        }
    }

    const int *captureDirs = pawnCaptures[side];
    int file = sq % 8;

    for (int i = 0; i < 2; i++) {
        int captureDir = captureDirs[i];

        if (
            (abs(captureDir) == +7 && file == 0) ||
            (abs(captureDir) == +9 && file == 7)
        ) {
            continue;
        }

        Square targetSq = sq + captureDir;

        if (!isOnBoard(targetSq)) {
            continue;
        }

        Piece targetPiece = g->board.board[targetSq];

        if (
            targetPiece != EMPTY &&
            getColor(targetPiece) != side
        ) {
            addPawnMove(moveList, moveCount, piece, sq, targetSq, targetPiece);
        }

        if (
            g->enPassantSq != NO_SQUARE &&
            targetSq == g->enPassantSq
        ) {
            Piece enPassantPawn = (side == WHITE) ? BLACK_PAWN : WHITE_PAWN;
            Move m = {piece, sq, targetSq, enPassantPawn, EMPTY, FLAG_ENPASSANT};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void addPawnMove(Move moveList[], int *moveCount, Piece piece, Square from, Square to, Piece captured) {
    Color side = getColor(piece);
    int rank = from / 8;
    int promoRank = (side == WHITE) ? 6 : 1;

    static const Piece promoPiece[2][4] = {
        {WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN}, 
        {BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN}
    };

    if (rank == promoRank) {
        const Piece *promo = promoPiece[side];
        for (int i = 0; i < 4; i++) {
            Move m = {piece, from, to, captured, promo[i], FLAG_PROMOTION};
            moveList[(*moveCount)++] = m;
        }
    } else {
        Move m = {piece, from, to, captured, EMPTY, FLAG_NONE};
        moveList[(*moveCount)++] = m;
    }
}**/