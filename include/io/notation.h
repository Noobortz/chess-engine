#ifndef NOTATION_H
#define NOTATION_H

#include "position/types.h"
#include "position/piece.h"
#include "position/game.h"

#define MAX_SAN_LENGTH 8

extern const char pieceToASCIITable[2][6];

extern const Piece ASCIIToPiece[256];
extern const char *squareToASCII[65];

static inline char pieceToASCII(Piece p) {
    if (isSamePiece(p, NO_PIECE)) {
        return '.';
    }

    return pieceToASCIITable[p.color][p.type];
}

static inline char *colorToStr(PieceColor color) {
    return (color == WHITE) ? "WHITE" : "BLACK";
}

void moveToSAN(Game *g, Move m, char *SAN);

#endif