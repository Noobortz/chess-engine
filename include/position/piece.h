#ifndef PIECE_H
#define PIECE_H

#include <stdbool.h>
#include "position/types.h"

typedef struct {
    PieceColor color;
    PieceType type;
} Piece;

static const Piece NO_PIECE = {
    .color = NO_COLOR,
    .type = NO_TYPE
};

static inline bool isNoPiece(Piece p) {
    return p.color == NO_COLOR && p.type == NO_TYPE;
}

#endif