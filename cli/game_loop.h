#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include "position/game.h"

#define MAX_INPUT_LENGTH 128

typedef enum {
    MOVE_RESULT_MOVE,
    MOVE_RESULT_COMMAND,
    MOVE_RESULT_QUIT
} PlayerAction;

void gameLoop(Game *g);

#endif