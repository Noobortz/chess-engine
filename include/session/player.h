#ifndef PLAYER_H
#define PLAYER_H

// -----------------------------------------------

#include "position/types.h"

// -----------------------------------------------

typedef enum {
    PLAYER_HUMAN, PLAYER_ENGINE, NO_PLAYER_TYPE
} PlayerType;

typedef struct {
    PlayerType type;
    int depth;
} PlayerConfig;

typedef struct {
    PlayerConfig playerConfig;
    PieceColor side;

    uint64_t remainingTime;
} Player;

// -----------------------------------------------

#endif