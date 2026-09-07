#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "session/game_config.h"
#include "util/utils.h"

// -----------------------------------------------

static void pickGameMode(GameMode *gameMode);
static bool parseGameMode(const char *input, GameMode *gameMode);

static void pickDepth(int *depth);

static void pickSide(PieceColor *humanSide);
static bool parseSide(const char *input, PieceColor *side);

// -----------------------------------------------

void initGameConfig(GameConfig *gameConfig) {
    gameConfig->gameMode = GAME_MODE_NONE;

    gameConfig->p1 = (Player){
        .playerConfig = (PlayerConfig){
            .type  = NO_PLAYER_TYPE,
            .depth = 0
        },

        .side = NO_COLOR,

        .remainingTime = 0
    };

    gameConfig->p2 = (Player){
        .playerConfig = (PlayerConfig){
            .type  = NO_PLAYER_TYPE,
            .depth = 0
        },

        .side = NO_COLOR,

        .remainingTime = 0
    };

    gameConfig->initialTime = 0;
    gameConfig->increment = 0;
}


void configureGame(GameConfig *gameConfig) {
    // GameConfig initialization -----------------------
    GameMode gameMode = GAME_MODE_NONE;
    PieceColor humanSide = NO_COLOR;
    int depth1 = 0;
    int depth2 = 0;

    // Game mode configuration -------------------------
    pickGameMode(&gameMode);

    // Get GameConfig values ---------------------------
    if (gameMode == GAME_MODE_PVE) {
        pickDepth(&depth1);
        putchar('\n');

        pickSide(&humanSide);
        putchar('\n');
    } 
    
    else if (gameMode == GAME_MODE_EVE) {
        printf("P1 depth:\n");
        pickDepth(&depth1);
        putchar('\n');

        printf("P2 depth:\n");
        pickDepth(&depth2);
        putchar('\n');
    }

    // GameConfig configuration ------------------------
    configureGameConfig(
        gameConfig, 
        gameMode, 
        humanSide, 
        depth1, 
        depth2
    );
}


void configureGameConfig(GameConfig *gameConfig, GameMode gameMode, PieceColor humanSide, int depth1, int depth2) {
    gameConfig->gameMode = gameMode;

    // PvP ---------------------------------------------
    if (gameMode == GAME_MODE_PVP) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = BLACK
        };
    }
    
    // PvE ---------------------------------------------
    else if (gameMode == GAME_MODE_PVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = NO_COLOR
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = NO_COLOR
        };

        gameConfig->p2.playerConfig.depth = depth1;

        gameConfig->p1.side = humanSide;
        gameConfig->p2.side = flipColor(humanSide);
    } 
    
    // EvE ---------------------------------------------
    else if (gameMode == GAME_MODE_EVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = BLACK
        };

        gameConfig->p1.playerConfig.depth = depth1;
        gameConfig->p2.playerConfig.depth = depth2;
    }

    // Time configuration ------------------------------
    gameConfig->initialTime = INITIAL_TIME;
    gameConfig->increment   = INCREMENT;

    gameConfig->p1.remainingTime = gameConfig->initialTime;
    gameConfig->p2.remainingTime = gameConfig->initialTime;
}


static void pickGameMode(GameMode *gameMode) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select game mode (pvp/pve/eve): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseGameMode(input, gameMode)) {
            return;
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


static void pickDepth(int *depth) {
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
            return;
        }

        printf("Invalid difficulty.\n\n");
    }
}


static void pickSide(PieceColor *humanSide) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select your side (white/black): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseSide(input, humanSide)) {
            return;
        }

        printf("Invalid side.\n\n");
    }
}


static bool parseSide(const char *input, PieceColor *side) {
    if (!strcmp(input, "white")) {
        *side = WHITE;
        return true;
    }

    if (!strcmp(input, "black")) {
        *side = BLACK;
        return true;
    }

    return false;
}