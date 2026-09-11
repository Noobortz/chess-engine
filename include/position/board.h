#ifndef BOARD_H
#define BOARD_H

// -----------------------------------------------

#include <stdint.h>
#include <stdbool.h>
#include "position/piece.h"
#include "position/types.h"

// -----------------------------------------------

typedef struct {
    Bitboard Bitboards[2][PIECE_TYPE_COUNT]; // [white/black][pawn/knight/bishop/rook/queen/king]
    Bitboard Occupancies[3];  // [white/black/both]
    Piece Board[64];
} Board;

typedef enum { 
    NO_CASTLE = 0, 
    CASTLE_WK = 1 << 0, 
    CASTLE_WQ = 1 << 1, 
    CASTLE_BK = 1 << 2, 
    CASTLE_BQ = 1 << 3 
} CastleRights;

// -----------------------------------------------

void clearBoard(Board *b);
void setPiece(Board *b, Square sq, Piece p);
void removePiece(Board *b, Square sq);
void initBoard(Board *b);

// -----------------------------------------------

static inline Piece getPiece(const Board *b, Square sq) {
    return b->Board[sq];
}

// -----------------------------------------------

#endif