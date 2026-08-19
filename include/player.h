#ifndef PLAYER_H
#define PLAYER_H

#include "io/notation.h"

typedef enum {
    PLAYER_HUMAN, PLAYER_ENGINE, PLAYER_NONE
} PlayerType;

typedef struct {
    PlayerType type;
    PieceColor side;
} Player;

#endif