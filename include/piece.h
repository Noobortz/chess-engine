#ifndef PIECE_H
#define PIECE_H

#include "types.h"

typedef int Piece;
enum {
    EMPTY,
    WHITE_PAWN, WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN, WHITE_KING,
    BLACK_PAWN, BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN, BLACK_KING
};

static inline Piece getPiece(Color color, PieceType type) {
    return (Piece)(color * 6 + type + 1);
}

static inline PieceType getType(Piece p) {
    if (p == EMPTY) {
        return NO_TYPE;
    } else {
        return (PieceType)((p - 1) % 6);
    }
}

static inline Color getColor(Piece p) {
    if (p >= WHITE_PAWN && p <= WHITE_KING) {
        return WHITE;
    } else if (p >= BLACK_PAWN && p <= BLACK_KING) {
        return BLACK;
    } else {
        return NO_COLOR;
    }
}

#endif