#ifndef GAME_LOOP_H
#define GAME_LOOP_H

// -----------------------------------------------

#include "position/game.h"
#include "session/game_config.h"

// -----------------------------------------------

#define MAX_INPUT_LENGTH 256
#define ESTIMATED_MOVES_REMAINING 30

typedef enum {
    INPUT_MOVE,
    INPUT_NEW,
    INPUT_FEN,
    INPUT_QUIT
} PlayerInput;

// -----------------------------------------------

void gameLoop(Game *g, GameConfig *gameConfig);

// -----------------------------------------------

#endif