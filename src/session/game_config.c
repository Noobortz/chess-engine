#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "session/game_config.h"
#include "util/utils.h"

//-------------------------------------------------

static void pickGameMode(GameConfig *gameConfig);
static bool parseGameMode(const char *input, GameMode *gameMode);

static void getDiff(int *depth);

static void pickSide(Player *p1, Player *p2);
static bool parseSide(const char *input, PieceColor *sideP1);

//-------------------------------------------------

void configureGame(GameConfig *gameConfig) {
    // Pick game mode ---------------------------------
    pickGameMode(gameConfig);

    // PvP --------------------------------------------
    if (gameConfig->gameMode == GAME_MODE_PVP) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = BLACK
        };
    }
    
    // PvE --------------------------------------------
    else if (gameConfig->gameMode == GAME_MODE_PVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = NO_COLOR
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = NO_COLOR
        };

        getDiff(&gameConfig->p2.playerConfig.depth);
        putchar('\n');

        pickSide(&gameConfig->p1, &gameConfig->p2);
        putchar('\n');
    } 
    
    // EvE --------------------------------------------
    else if (gameConfig->gameMode == GAME_MODE_EVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = BLACK
        };

        printf("P1 depth:\n");
        getDiff(&gameConfig->p1.playerConfig.depth);
        putchar('\n');

        printf("P2 depth:\n");
        getDiff(&gameConfig->p2.playerConfig.depth);
        putchar('\n');
    }

    // Time configuration -----------------------------
    gameConfig->initialTime = INITIAL_TIME;
    gameConfig->increment   = INCREMENT;

    gameConfig->p1.remainingTime = gameConfig->initialTime;
    gameConfig->p2.remainingTime = gameConfig->initialTime;
}


static void pickGameMode(GameConfig *gameConfig) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select game mode (pvp/pve/eve): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseGameMode(input, &gameConfig->gameMode)) {
            break;
        }

        printf("Invalid game mode.\n\n");
    }
}


static bool parseGameMode(const char *input, GameMode *gameMode) {
    if (!strcmp(input, "pvp")) {
        *gameMode = GAME_MODE_PVP;
        return true;
    }
    
    if (!strcmp(input, "pve")) {
        *gameMode = GAME_MODE_PVE;
        return true;
    }

    if (!strcmp(input, "eve")) {
        *gameMode = GAME_MODE_EVE;
        return true;
    }

    return false;
}


static void getDiff(int *depth) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select difficulty: ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        int tempDepth = (int)strtol(input, NULL, 10);
        if (tempDepth > 0) {
            *depth = tempDepth;
            break;
        }

        printf("Invalid difficulty.\n\n");
    }
}


static void pickSide(Player *p1, Player *p2) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select your side (white/black): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseSide(input, &p1->side)) {
            p2->side = (p1->side == WHITE) ? BLACK : WHITE;
            break;
        }

        printf("Invalid side.\n\n");
    }
}


static bool parseSide(const char *input, PieceColor *sideP1) {
    if (!strcmp(input, "white")) {
        *sideP1 = WHITE;
        return true;
    }

    if (!strcmp(input, "black")) {
        *sideP1 = BLACK;
        return true;
    }

    return false;
}