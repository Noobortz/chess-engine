#include "move_gen_bb.h"
#include "game.h"
#include "move.h"
#include "attack_bb.h"
#include "bitboard.h"

static int filterMovesBB(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount);

static void generateJumpMovesBB(const Game *g, Move moveList[], Color color, PieceType type, int *moveCount);
static void generateCastlingMoves(const Game *g, Move moveList[], Color color, PieceType type, int *moveCount);


void generateMovesBB(Game *g, Move moveList[], int *moveCount) {
    Move pseudoMoveList[MAX_MOVE_COUNT];
    int pseudoMoveCount = 0;

    Color side = g->turn;

    generateJumpMovesBB(g, pseudoMoveList, side, KNIGHT, &pseudoMoveCount);
    generateJumpMovesBB(g, pseudoMoveList, side, KING, &pseudoMoveCount);
    generateCastlingMoves(g, pseudoMoveList, side, KING, &pseudoMoveCount);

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


/**static void generateSlidingMoves(const Game *g, Move moveList[], Square sq, int *moveCount) {
    Piece piece = g->board.board[sq];
    PieceType type = getType(piece);
    Color color = getColor(piece);

    const int *dirs = pieceDirs[type];
    int dirNum = dirCount[type];

    for (int dirId = 0; dirId < dirNum; dirId++) {
        Square targetSq = sq;

        while (canSlide(targetSq, dirs[dirId])) {
            targetSq += dirs[dirId];
            Piece targetPiece = g->board.board[targetSq];

            if (targetPiece == EMPTY) {
                Move m = {piece, sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
                moveList[(*moveCount)++] = m;
            } else if (getColor(targetPiece) != color) {
                Move m = {piece, sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
                moveList[(*moveCount)++] = m;
                break;
            } else {
                break;
            }
        }
    }
}**/


static void generateJumpMovesBB(const Game *g, Move moveList[], Color color, PieceType type, int *moveCount) {
    Bitboard pieces = g->board.bitboards[bitboardIndex(color, type)];

    Bitboard attacks = 0ULL;

    while (pieces) {
        Square sq = popLSB(&pieces);

        if (type == KNIGHT) {
            attacks = knightAttacks[sq];
        } else if (type == KING) {
            attacks = kingAttacks[sq];
        } else {
            return;
        }

        attacks &= ~g->board.occupancies[color];

        while (attacks) {
            Square targetSq = popLSB(&attacks);
            Piece targetPiece = g->board.board[targetSq];

            Move m = {getPiece(color, type), sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void generateCastlingMoves(const Game *g, Move moveList[], Color color, PieceType type, int *moveCount) {
    Piece piece = getPiece(color, type);
    Square sq = getLSB(g->board.bitboards[piece]);

    if (color == WHITE) {
        if ((g->castling & CASTLE_WK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f1) | (1ULL << g1))) &&
                !isSquareAttackedBB(g, e1, flipColor(color)) &&
                !isSquareAttackedBB(g, f1, flipColor(color)) &&
                !isSquareAttackedBB(g, g1, flipColor(color))
                ) {
                    Move m = {piece, sq, g1, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_WQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b1) | (1ULL << c1) | (1ULL << d1))) &&
                !isSquareAttackedBB(g, e1, flipColor(color)) &&
                !isSquareAttackedBB(g, b1, flipColor(color)) &&
                !isSquareAttackedBB(g, c1, flipColor(color)) &&
                !isSquareAttackedBB(g, d1, flipColor(color))
            ) {
                Move m = {piece, sq, c1, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
            }
        }
    } else if (g->turn == BLACK) {
        if ((g->castling & CASTLE_BK)) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << f8) | (1ULL << g8))) &&
                !isSquareAttackedBB(g, e8, flipColor(color)) &&
                !isSquareAttackedBB(g, f8, flipColor(color)) &&
                !isSquareAttackedBB(g, g8, flipColor(color))
                ) {
                    Move m = {piece, sq, g8, EMPTY, EMPTY, FLAG_CASTLE};
                    moveList[(*moveCount)++] = m;
            } 
        }
        
        if (g->castling & CASTLE_BQ) {
            if (
                !(g->board.occupancies[BOTH] & ((1ULL << b8) | (1ULL << c8) | (1ULL << d8))) &&
                !isSquareAttackedBB(g, e8, flipColor(color)) &&
                !isSquareAttackedBB(g, b8, flipColor(color)) &&
                !isSquareAttackedBB(g, c8, flipColor(color)) &&
                !isSquareAttackedBB(g, d8, flipColor(color))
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
    Color color = getColor(piece);

    const int dir = pawnForward[color];

    int startRank = (color == WHITE) ? 1 : 6;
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

    const int *captureDirs = pawnCaptures[color];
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
            getColor(targetPiece) != color
        ) {
            addPawnMove(moveList, moveCount, piece, sq, targetSq, targetPiece);
        }

        if (
            g->enPassantSq != NO_SQUARE &&
            targetSq == g->enPassantSq
        ) {
            Piece enPassantPawn = (color == WHITE) ? BLACK_PAWN : WHITE_PAWN;
            Move m = {piece, sq, targetSq, enPassantPawn, EMPTY, FLAG_ENPASSANT};
            moveList[(*moveCount)++] = m;
        }
    }
}


static void addPawnMove(Move moveList[], int *moveCount, Piece piece, Square from, Square to, Piece captured) {
    Color color = getColor(piece);
    int rank = from / 8;
    int promoRank = (color == WHITE) ? 6 : 1;

    static const Piece promoPiece[2][4] = {
        {WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN}, 
        {BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN}
    };

    if (rank == promoRank) {
        const Piece *promo = promoPiece[color];
        for (int i = 0; i < 4; i++) {
            Move m = {piece, from, to, captured, promo[i], FLAG_PROMOTION};
            moveList[(*moveCount)++] = m;
        }
    } else {
        Move m = {piece, from, to, captured, EMPTY, FLAG_NONE};
        moveList[(*moveCount)++] = m;
    }
}


static bool isValidCastle(const Game *g, const Move *m, Color side) {
    if (inCheck(g, side)) {
        return false;
    }

    Color oppSide = flipColor(side);

    switch (m->to) {
        case g1: {
            return (!isSquareAttacked(g, e1, oppSide) &&
                    !isSquareAttacked(g, f1, oppSide) &&
                    !isSquareAttacked(g, g1, oppSide));
        }
        case c1: {
            return (!isSquareAttacked(g, e1, oppSide) &&
                    !isSquareAttacked(g, d1, oppSide) &&
                    !isSquareAttacked(g, c1, oppSide));
        }
        case g8: {
            return (!isSquareAttacked(g, e8, oppSide) &&
                    !isSquareAttacked(g, f8, oppSide) &&
                    !isSquareAttacked(g, g8, oppSide));
        }
        case c8: {
            return (!isSquareAttacked(g, e8, oppSide) &&
                    !isSquareAttacked(g, d8, oppSide) &&
                    !isSquareAttacked(g, c8, oppSide));
        }
    }

    return true;
}**/