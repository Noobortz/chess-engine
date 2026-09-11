#ifndef PIECE_H
#define PIECE_H

// -----------------------------------------------

#include <stdbool.h>
#include "position/types.h"

#define PIECE_TYPE_COUNT 6

// -----------------------------------------------

typedef struct {
    PieceColor color;
    PieceType type;
} Piece;

static const Piece NO_PIECE = {
    .color = NO_COLOR,
    .type = NO_TYPE
};

// -----------------------------------------------

static inline bool isSamePiece(Piece a, Piece b) {
    return (a.color == b.color && a.type == b.type);
}

// -----------------------------------------------

#endif