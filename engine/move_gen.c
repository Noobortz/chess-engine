#include <math.h>
#include "move_gen.h"
#include "game.h"
#include "move.h"
#include "attack.h"

const int pawnForward[2] = {+8, -8};
const int pawnCaptures[2][2] = {
    {+7, +9},
    {-7, -9}
};

const int knightDirs[8] = {+17, +15, +10, +6, -6, -10, -15, -17};
const int bishopDirs[4] = {+9, +7, -7, -9};
const int rookDirs[4] = {+8, -8, +1, -1};
const int queenDirs[8] = {+9, +7, -7, -9, +8, -8, +1, -1};
const int kingDirs[8] = {+9, +7, -7, -9, +8, -8, +1, -1};

const int dirCount[MAX_PIECE_TYPE] = {
    0,
    8,
    4,
    4,
    8,
    8
};

const int* pieceDirs[MAX_PIECE_TYPE] = {
    NULL,
    knightDirs,
    bishopDirs,
    rookDirs,
    queenDirs,
    kingDirs
};

static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount);

static void generateSlidingMoves(const Game *g, Move moveList[], Square sq, int *moveCount);
static void generateJumpMoves(const Game *g, Move moveList[], Square sq, int *moveCount);
static void generateCastlingMoves(const Game *g, Move moveList[], Square sq, int *moveCount);
static void generatePawnMoves(const Game *g, Move moveList[], Square sq, int *moveCount);
static void addPawnMove(Move moveList[], int *moveCount, Piece piece, Square from, Square to, Piece captured);

static bool isValidCastle(const Game *g, const Move *m, Color side);


int generateMoves(Game *g, Move moveList[]) {
    Move pseudoMoveList[MAX_MOVE_COUNT] = {0};
    int pseudoMoveCount = 0;

    for (Square sq = a1; sq <= h8; sq++) {
        Piece piece = g->board.board[sq];

        if (piece == EMPTY) {
            continue;
        }

        if (getColor(piece) != g->turn) {
            continue;
        }

        switch (getType(piece)) {
            case PAWN: {
                generatePawnMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            case KNIGHT: {
                generateJumpMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            case BISHOP: {
                generateSlidingMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            case ROOK: {
                generateSlidingMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            case QUEEN: {
                generateSlidingMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            case KING: {
                generateJumpMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                generateCastlingMoves(g, pseudoMoveList, sq, &pseudoMoveCount);
                break;
            }

            default: {
                break;
            }
        }
    }

    int moveCount = filterMoves(g, moveList, pseudoMoveList, pseudoMoveCount);

    return moveCount;
}


static int filterMoves(Game *g, Move moveList[], const Move pseudoMoveList[], int pseudoMoveCount) {
    int moveCount = 0;
    Color side = g->turn;

    for (int i = 0; i < pseudoMoveCount; i++) {
        const Move *m = &pseudoMoveList[i];

        if (m->flags == FLAG_CASTLE) {
            if (isValidCastle(g, m, side)) {
                moveList[moveCount++] = *m;
            }
            continue;
        }

        makeMove(g, m);

        if (!inCheck(g, side)) {
            moveList[moveCount++] = *m;
        }

        unmakeMove(g);
    }

    return moveCount;
}


static void generateSlidingMoves(const Game *g, Move moveList[], Square sq, int *moveCount) {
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
}


static void generateJumpMoves(const Game *g, Move moveList[], Square sq, int *moveCount) {
    Piece piece = g->board.board[sq];
    PieceType type = getType(piece);
    Color color = getColor(piece);

    const int *dirs = pieceDirs[type];
    const int dirNum = dirCount[type];

    for (int dirId = 0; dirId < dirNum; dirId++) {
        Square targetSq = sq + dirs[dirId];

        if (type == KNIGHT) {
            if (!isValidKnightJump(sq, targetSq)) {
                    continue;
            }
        } else if (type == KING) {
            if (!isValidKingStep(sq, targetSq)) {
                    continue;
            }
        }

        Piece targetPiece = g->board.board[targetSq];

        if (getColor(targetPiece) == color) {
            continue;
        }

        Move m = {piece, sq, targetSq, targetPiece, EMPTY, FLAG_NONE};
        moveList[(*moveCount)++] = m;
    }
}


static void generateCastlingMoves(const Game *g, Move moveList[], Square sq, int *moveCount) {
    Piece piece = g->board.board[sq];

    if (g->turn == WHITE) {
        if (
            (g->castling & CASTLE_WK) &&
            (g->board.board[f1] == EMPTY) &&
            (g->board.board[g1] == EMPTY)
            ) {
                Move m = {piece, sq, g1, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
        } 
        
        if (
            (g->castling & CASTLE_WQ) &&
            (g->board.board[b1] == EMPTY) &&
            (g->board.board[c1] == EMPTY) &&
            (g->board.board[d1] == EMPTY)
            ) {
                Move m = {piece, sq, c1, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
        }
    } else if (g->turn == BLACK) {
        if (
            (g->castling & CASTLE_BK) &&
            (g->board.board[f8] == EMPTY) &&
            (g->board.board[g8] == EMPTY)
            ) {
                Move m = {piece, sq, g8, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
        } 
        
        if (
            (g->castling & CASTLE_BQ) &&
            (g->board.board[b8] == EMPTY) &&
            (g->board.board[c8] == EMPTY) &&
            (g->board.board[d8] == EMPTY)
            ) {
                Move m = {piece, sq, c8, EMPTY, EMPTY, FLAG_CASTLE};
                moveList[(*moveCount)++] = m;
        }
    }
}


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


bool isValidKnightJump(Square from, Square to) {
    if (!isOnBoard(to)) {
        return false;
    }

    int offsetFile = abs(from % 8 - to % 8);
    int offsetRank = abs(from / 8 - to / 8);

    if (!(
        (offsetFile == 1 && offsetRank == 2) ||
        (offsetFile == 2 && offsetRank == 1)
    )) {
        return false;
    }

    return true;
}


bool isValidKingStep(Square from, Square to) {
    if (!isOnBoard(to)) {
        return false;
    }

    int offsetFile = abs(from % 8 - to % 8);
    int offsetRank = abs(from / 8 - to / 8);

    if (!(offsetFile <= 1 && offsetRank <= 1)) {
        return false;
    }

    return true;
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
}


bool canSlide(Square sq, int dir) {
    int file = sq % 8;
    int rank = sq / 8;

    switch (dir) {
        case +1: {
            return file < 7;
        }

        case -1: {
            return file > 0;
        }

        case +8: {
            return rank < 7;
        }

        case -8: {
            return rank > 0;
        }

        case +9: {
            return (file < 7 && rank < 7);
        }

        case -9: {
            return (file > 0 && rank > 0);
        }

        case +7: {
            return (file > 0 && rank < 7);
        }

        case -7: {
            return (file < 7 && rank > 0);
        }

        default: {
            return false;
        }
    }

    return false;
}