#include <stdio.h>
#include "api/engine.h"
#include "game_loop.h"

// -----------------------------------------------

int main(void) {
    Game *g = engineCreateGame();

    printf("Chess engine starting...\n\n");
    engineInit(64);

    GameConfig *gameConfig = engineCreateGameConfig();
    configureGame(gameConfig);

    // -----------------------------------------------

    engineNewGame(g);
    gameLoop(g, gameConfig);

    // -----------------------------------------------

    engineDestroyGame(g);
    engineShutdown();

    return 0;
}