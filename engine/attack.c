#include <stdbool.h>
#include <stdio.h>
#include "attack.h"
#include "game.h"
#include "move_gen.h"

static bool isAttackedByPawn(const Game *g, Square sq, Color bySide);
static bool isAttackedByKnight(const Game *g, Square sq, Color bySide);
static bool isAttackedByKing(const Game *g, Square sq, Color bySide);
static bool isOrthogonallyAttacked(const Game *g, Square sq, Color bySide);
static bool isDiagonallyAttacked(const Game *g, Square sq, Color bySide);


bool isSquareAttacked(const Game *g, Square sq, Color bySide) {
    if (isAttackedByPawn(g, sq, bySide)) {
        return true;
    }

    if (isAttackedByKnight(g, sq, bySide)) {
        return true;
    }

    if (isAttackedByKing(g, sq, bySide)) {
        return true;
    }

    if (isOrthogonallyAttacked(g, sq, bySide)) {
        return true;
    }

    if (isDiagonallyAttacked(g, sq, bySide)) {
        return true;
    }

    return false;
}


static bool isAttackedByPawn(const Game *g, Square sq, Color bySide) {
    const int *captureDirs = pawnCaptures[flipColor(bySide)];
    int file = sq % 8;

    for (int i = 0; i < 2; i++) {
        int captureDir = captureDirs[i];

        if (
            (abs(captureDir) == +7 && file == 0)||
            (abs(captureDir) == +9 && file == 7)
        ) {
            continue;
        }

        Square targetSq = sq + captureDir;

        if (!isOnBoard(targetSq)) {
            continue;
        }

        Piece targetPiece = g->board.board[targetSq];

        if (getColor(targetPiece) == bySide &&
            getType(targetPiece) == PAWN
        ) {
            return true;
        }
    }

    return false;
}


static bool isAttackedByKnight(const Game *g, Square sq, Color bySide) {
    const int *dirs = knightDirs;
    const int dirNum = dirCount[KNIGHT];

    for (int i = 0; i < dirNum; i++) {
        Square targetSq = sq + dirs[i];

        if (!isValidKnightJump(sq, targetSq)) {
            continue;
        }

        Piece targetPiece = g->board.board[targetSq];

        if (getColor(targetPiece) == bySide &&
            getType(targetPiece) == KNIGHT
        ) {
            return true;
        }
    }

    return false;
}


static bool isAttackedByKing(const Game *g, Square sq, Color bySide) {
    const int *dirs = kingDirs;
    const int dirNum = dirCount[KING];

    for (int i = 0; i < dirNum; i++) {
        Square targetSq = sq + dirs[i];

        if (!isValidKingStep(sq, targetSq)) {
            continue;
        }

        Piece targetPiece = g->board.board[targetSq];

        if (getColor(targetPiece) == bySide &&
            getType(targetPiece) == KING
        ) {
            return true;
        }
    }

    return false;
}


static bool isOrthogonallyAttacked(const Game *g, Square sq, Color bySide) {
    const int *dirs = rookDirs;
    const int dirNum = dirCount[ROOK];

    for (int i = 0; i < dirNum; i++) {
        Square targetSq = sq;
        int dir = dirs[i];

        while (canSlide(targetSq, dir)) {
            targetSq += dir;
            Piece targetPiece = g->board.board[targetSq];

            if (targetPiece != EMPTY) {
                if (getColor(targetPiece) != bySide) {
                    break;
                }

                if (getType(targetPiece) == ROOK || getType(targetPiece) == QUEEN) {
                    return true;
                } else {
                    break;
                } 
            }
        }
    }

    return false;
}


static bool isDiagonallyAttacked(const Game *g, Square sq, Color bySide) {
    const int *dirs = bishopDirs;
    const int dirNum = dirCount[BISHOP];

    for (int i = 0; i < dirNum; i++) {
        Square targetSq = sq;
        int dir = dirs[i];

        while (canSlide(targetSq, dir)) {
            targetSq += dir;
            Piece targetPiece = g->board.board[targetSq];

            if (targetPiece != EMPTY) {
                if (getColor(targetPiece) != bySide) {
                    break;
                }

                if (getType(targetPiece) == BISHOP || getType(targetPiece) == QUEEN) {
                    return true;
                } else {
                    break;
                } 
            }
        }
    }

    return false;
}


bool inCheck(const Game *g, Color side) {
    Piece king = (side == WHITE) ? WHITE_KING : BLACK_KING;

    for (int i = 0; i < 64; i++) {
        if (g->board.board[i] == king) {
            return isSquareAttacked(g, (Square)i, flipColor(side));
        }
    }

    return false;
}