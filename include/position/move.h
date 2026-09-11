#ifndef MOVE_H
#define MOVE_H

// -----------------------------------------------

#include "position/piece.h"
#include "position/types.h"

// -----------------------------------------------

typedef enum {
    NO_FLAG          = 0,
    FLAG_CAPTURE     = 1 << 0,
    FLAG_PROMOTION   = 1 << 1,
    FLAG_EN_PASSANT  = 1 << 2,
    FLAG_CASTLE      = 1 << 3,
    FLAG_DOUBLE_PUSH = 1 << 4,
} MoveFlag;

typedef struct {
    Piece piece;
    Square from, to;
    Piece captured;
    Piece promotion;
    uint8_t flags;
} Move;

static const Move NO_MOVE = {
    .piece     = NO_PIECE,
    .from      = NO_SQUARE,
    .to        = NO_SQUARE,
    .captured  = NO_PIECE,
    .promotion = NO_PIECE,
    .flags     = NO_FLAG,
};

// -----------------------------------------------

static inline bool isSameMove(Move a, Move b) {
    return (
        isSamePiece(a.piece, b.piece) &&
        a.from == b.from &&
        a.to == b.to &&
        isSamePiece(a.captured, b.captured) &&
        isSamePiece(a.promotion, b.promotion) &&
        a.flags == b.flags
    );
}

// -----------------------------------------------

#endif