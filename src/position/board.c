#include <stdio.h>
#include <string.h>
#include "position/board.h"
#include "util/bit_funcs.h"
#include "io/notation.h"

// -----------------------------------------------

void clearBoard(Board *b) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++){
            b->Bitboards[i][j] = 0ULL;
        }
    }

    for (int i = 0; i < 3; i++){
        b->Occupancies[i] = 0ULL;
    }

    for (int i = 0; i < 64; i++) {
        b->Board[i] = NO_PIECE;
    }
}


void setPiece(Board *b, Square sq, Piece p) {
    if (isSamePiece(p, NO_PIECE)) {
        return;
    }

    setBit(&b->Bitboards[p.color][p.type], sq);
    setBit(&b->Occupancies[p.color] , sq);
    b->Occupancies[BOTH] = b->Occupancies[WHITE] | b->Occupancies[BLACK];

    b->Board[sq] = p;
}


void removePiece(Board *b, Square sq) {
    Piece p = getPiece(b, sq);

    if (isSamePiece(p, NO_PIECE)) {
        return;
    }
    
    clearBit(&b->Bitboards[p.color][p.type], sq);
    clearBit(&b->Occupancies[p.color], sq);
    b->Occupancies[BOTH] = b->Occupancies[WHITE] | b->Occupancies[BLACK];

    b->Board[sq] = NO_PIECE;
}


void initBoard(Board *b) {
    clearBoard(b);

    setPiece(b, a1, (Piece){WHITE, ROOK});
    setPiece(b, b1, (Piece){WHITE, KNIGHT});
    setPiece(b, c1, (Piece){WHITE, BISHOP});
    setPiece(b, d1, (Piece){WHITE, QUEEN});
    setPiece(b, e1, (Piece){WHITE, KING});
    setPiece(b, f1, (Piece){WHITE, BISHOP});
    setPiece(b, g1, (Piece){WHITE, KNIGHT});
    setPiece(b, h1, (Piece){WHITE, ROOK});

    for (Square sq = a2; sq <= h2; sq++) {
        setPiece(b, sq, (Piece){WHITE, PAWN});
    }

    setPiece(b, a8, (Piece){BLACK, ROOK});
    setPiece(b, b8, (Piece){BLACK, KNIGHT});
    setPiece(b, c8, (Piece){BLACK, BISHOP});
    setPiece(b, d8, (Piece){BLACK, QUEEN});
    setPiece(b, e8, (Piece){BLACK, KING});
    setPiece(b, f8, (Piece){BLACK, BISHOP});
    setPiece(b, g8, (Piece){BLACK, KNIGHT});
    setPiece(b, h8, (Piece){BLACK, ROOK});

    for (Square sq = a7; sq <= h7; sq++) {
        setPiece(b, sq, (Piece){BLACK, PAWN});
    }
}