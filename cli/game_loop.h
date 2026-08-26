#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include "position/game.h"

#define MAX_INPUT_LENGTH 128

typedef enum {
    INPUT_MOVE,
    INPUT_NEW,
    INPUT_UNDO,
    INPUT_FEN,
    INPUT_QUIT
} PlayerInput;

void gameLoop(Game *g);

#endif