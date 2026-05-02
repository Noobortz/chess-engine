#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include <stdbool.h>
#include "piece.h"
#include "types.h"

typedef struct {
    Bitboard bitboards[12];
    Bitboard occupancies[3];
    Piece board[64];
} Board;

typedef enum { 
    CASTLE_NONE = 0, 
    CASTLE_WK = 1 << 0, 
    CASTLE_WQ = 1 << 1, 
    CASTLE_BK = 1 << 2, 
    CASTLE_BQ = 1 << 3 
} CastleRight;

static inline int bitboardIndex(Color color, PieceType type) {
    return (int)color * 6 + (int)type;
}

void clearBoard(Board *board);
void setPiece(Board *b, Square sq, Piece p);
void removePiece(Board *b, Square sq);
void initBoard(Board *b);

#endif