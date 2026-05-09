#ifndef NOTATION_H
#define NOTATION_H

#include "types.h"
#include "piece.h"

extern const Piece ASCIIToPiece[256];
extern const char* squareToASCII[65];

extern const char pieceToASCIITable[2][6];

static inline char pieceToASCII(Piece p) {
    if (isNoPiece(p)) {
        return '.';
    }

    return pieceToASCIITable[p.color][p.type];
}

#endif