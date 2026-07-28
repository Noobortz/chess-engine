#ifndef NOTATION_H
#define NOTATION_H

#include "types.h"
#include "piece.h"
#include "game.h"

#define MAX_SAN_LENGTH 9

extern const char pieceToASCIITable[2][6];

extern const Piece ASCIIToPiece[256];
extern const char* squareToASCII[65];

static inline char pieceToASCII(Piece p) {
    if (isNoPiece(p)) {
        return '.';
    }

    return pieceToASCIITable[p.color][p.type];
}

void moveToSAN(Game *g, Move move, char *SAN);

#endif