#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include "session/player.h"

#define INITIAL_TIME 600000; // 10 min
#define INCREMENT    0000;

#define MAX_INPUT_LENGTH 256

typedef enum {
    GAME_MODE_PVP,
    GAME_MODE_PVE,
    GAME_MODE_EVE
} GameMode;

typedef struct {
    GameMode gameMode;

    Player p1;
    Player p2;

    uint64_t initialTime;
    uint64_t increment;
} GameConfig;

void configureGame(GameConfig *gameConfig);

#endif