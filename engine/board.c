#include <stdio.h>
#include <string.h>
#include "board.h"
#include "bitboard.h"
#include "notation.h"

void clearBoard(Board *b) {
    for (int i = 0; i < 12; i++){
        b->bitboards[i] = 0ULL;
    }

    for (int i = 0; i < 3; i++){
        b->occupancies[i] = 0ULL;
    }

    memset(&b->board, EMPTY, sizeof(b->board));
}


void setPiece(Board *b, Square sq, Piece p) {
    if (p == EMPTY) {
        return;
    }

    Color color = getColor(p);

    setBit(&b->bitboards[p - 1], sq);
    setBit(&b->occupancies[color] , sq);
    b->occupancies[BOTH] = b->occupancies[WHITE] | b->occupancies[BLACK];
    b->board[sq] = p;
}


void removePiece(Board *b, Square sq) {
    Piece p = b->board[sq];

    if (p == EMPTY) {
        return;
    }

    Color color = getColor(p);

    clearBit(&b->bitboards[p - 1], sq);
    clearBit(&b->occupancies[color] , sq);
    b->occupancies[BOTH] = b->occupancies[WHITE] | b->occupancies[BLACK];
    b->board[sq] = EMPTY;
}


void initBoard(Board *b) {
    clearBoard(b);

    setPiece(b, a1, WHITE_ROOK);
    setPiece(b, b1, WHITE_KNIGHT);
    setPiece(b, c1, WHITE_BISHOP);
    setPiece(b, d1, WHITE_QUEEN);
    setPiece(b, e1, WHITE_KING);
    setPiece(b, f1, WHITE_BISHOP);
    setPiece(b, g1, WHITE_KNIGHT);
    setPiece(b, h1, WHITE_ROOK);

    for (Square sq = a2; sq <= h2; sq++) {
        setPiece(b, sq, WHITE_PAWN);
    }

    setPiece(b, a8, BLACK_ROOK);
    setPiece(b, b8, BLACK_KNIGHT);
    setPiece(b, c8, BLACK_BISHOP);
    setPiece(b, d8, BLACK_QUEEN);
    setPiece(b, e8, BLACK_KING);
    setPiece(b, f8, BLACK_BISHOP);
    setPiece(b, g8, BLACK_KNIGHT);
    setPiece(b, h8, BLACK_ROOK);

    for (Square sq = a7; sq <= h7; sq++) {
        setPiece(b, sq, BLACK_PAWN);
    }
}