#ifndef NOTATION_H
#define NOTATION_H

#include "types.h"

extern const char pieceToASCII[13];
extern const int ASCIIToPiece[256];
extern const char* squareToASCII[65];

/**static inline int getFile(Square sq) {
    return 'a' + (sq % 8);
}

static inline int getRank(Square sq) {
    return (sq / 8) + 1;
}**/

#endif