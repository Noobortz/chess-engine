#ifndef NOTATION_H
#define NOTATION_H

// -----------------------------------------------

#include "position/types.h"
#include "position/piece.h"
#include "position/game.h"

#define MAX_SAN_LENGTH 8

// -----------------------------------------------

extern const char PieceToASCII[2][PIECE_TYPE_COUNT];

extern const Piece ASCIIToPiece[256];
extern const char *SquareToASCII[65];

// -----------------------------------------------

void moveToSAN(Game *g, Move m, char *SAN);

// -----------------------------------------------

static inline char pieceToASCII(Piece p) {
    if (isSamePiece(p, NO_PIECE)) {
        return '.';
    }

    return PieceToASCII[p.color][p.type];
}

static inline char *colorToStr(PieceColor color) {
    return (color == WHITE) ? "WHITE" : "BLACK";
}

// -----------------------------------------------

#endif