#ifndef PARSER_H
#define PARSER_H

#include "position/move.h"

bool parseMove(const char *input, Square *from, Square *to, PieceType *promoType);
bool findMove(const Move moveList[], int moveCount, Square from, Square to, PieceType promoType, Move *m);

#endif