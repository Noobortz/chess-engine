#ifndef MOVE_H
#define MOVE_H

#include "piece.h"
#include "types.h"

typedef enum { 
    FLAG_NONE = 0, 
    FLAG_DOUBLE_PAWN = 1 << 0, 
    FLAG_CASTLE = 1 << 1, 
    FLAG_PROMOTION = 1 << 2, 
    FLAG_ENPASSANT = 1 << 3 
} MoveFlags;

typedef struct {
    Piece piece;
    Square from, to;
    Piece captured;
    Piece promotion;
    int flags;
    int orderScore;
} Move;

static const Move NO_MOVE = {
    .piece     = NO_PIECE,
    .from      = NO_SQUARE,
    .to        = NO_SQUARE,
    .captured  = NO_PIECE,
    .promotion = NO_PIECE,
    .flags = 0,
    .orderScore = 0
};

#endif