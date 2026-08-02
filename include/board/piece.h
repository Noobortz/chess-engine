#ifndef PIECE_H
#define PIECE_H

#include <stdbool.h>
#include "board/types.h"

typedef struct {
    PieceType type;
    PieceColor color;
} Piece;

static const Piece NO_PIECE = {
    .type = NO_TYPE,
    .color = NO_COLOR
};

static inline bool isNoPiece(Piece p) {
    return p.type == NO_TYPE && p.color == NO_COLOR;
}

#endif