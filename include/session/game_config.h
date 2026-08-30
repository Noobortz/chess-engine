#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include "session/player.h"

#define TIME_CONTROL 600000; // 10 mins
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
} GameConfig;

void configureGame(GameConfig *gameConfig);

#endif