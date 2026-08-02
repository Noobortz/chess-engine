#include <stdio.h>
#include <string.h>
#include "board/board.h"
#include "util/bit_funcs.h"
#include "io/notation.h"

void clearBoard(Board *b) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++){
            b->bitboards[i][j] = 0ULL;
        }
    }

    for (int i = 0; i < 3; i++){
        b->occupancies[i] = 0ULL;
    }

    for (int i = 0; i < 64; i++) {
        b->board[i] = NO_PIECE;
    }
}


void setPiece(Board *b, Square sq, Piece p) {
    if (isNoPiece(p)) {
        return;
    }

    setBit(&b->bitboards[p.color][p.type], sq);
    setBit(&b->occupancies[p.color] , sq);
    b->occupancies[BOTH] = b->occupancies[WHITE] | b->occupancies[BLACK];
    b->board[sq] = p;
}


void removePiece(Board *b, Square sq) {
    Piece p = b->board[sq];

    if (isNoPiece(p)) {
        return;
    }
    
    clearBit(&b->bitboards[p.color][p.type], sq);
    clearBit(&b->occupancies[p.color] , sq);
    b->occupancies[BOTH] = b->occupancies[WHITE] | b->occupancies[BLACK];
    b->board[sq] = NO_PIECE;
}


void initBoard(Board *b) {
    clearBoard(b);

    setPiece(b, a1, (Piece){ROOK,   WHITE});
    setPiece(b, b1, (Piece){KNIGHT, WHITE});
    setPiece(b, c1, (Piece){BISHOP, WHITE});
    setPiece(b, d1, (Piece){QUEEN,  WHITE});
    setPiece(b, e1, (Piece){KING,   WHITE});
    setPiece(b, f1, (Piece){BISHOP, WHITE});
    setPiece(b, g1, (Piece){KNIGHT, WHITE});
    setPiece(b, h1, (Piece){ROOK,   WHITE});

    for (Square sq = a2; sq <= h2; sq++) {
        setPiece(b, sq, (Piece){PAWN, WHITE});
    }

    setPiece(b, a8, (Piece){ROOK,   BLACK});
    setPiece(b, b8, (Piece){KNIGHT, BLACK});
    setPiece(b, c8, (Piece){BISHOP, BLACK});
    setPiece(b, d8, (Piece){QUEEN,  BLACK});
    setPiece(b, e8, (Piece){KING,   BLACK});
    setPiece(b, f8, (Piece){BISHOP, BLACK});
    setPiece(b, g8, (Piece){KNIGHT, BLACK});
    setPiece(b, h8, (Piece){ROOK,   BLACK});

    for (Square sq = a7; sq <= h7; sq++) {
        setPiece(b, sq, (Piece){PAWN, BLACK});
    }
}