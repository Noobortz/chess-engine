#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include <stdbool.h>
#include "position/piece.h"
#include "position/types.h"

typedef struct {
    Bitboard bitboards[2][6]; // [white/black][pawn/knight/bishop/rook/queen/king]
    Bitboard occupancies[3];  // [white/black/both]
    Piece board[64];
} Board;

typedef enum { 
    CASTLE_NONE = 0, 
    CASTLE_WK = 1 << 0, 
    CASTLE_WQ = 1 << 1, 
    CASTLE_BK = 1 << 2, 
    CASTLE_BQ = 1 << 3 
} CastleRights;

void clearBoard(Board *board);
void setPiece(Board *b, Square sq, Piece p);
void removePiece(Board *b, Square sq);

static inline Piece getPiece(const Board *b, Square sq) {
    return b->board[sq];
}

void initBoard(Board *b);

#endif