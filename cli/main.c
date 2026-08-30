#include <stdio.h>
#include "api/engine.h"
#include "game_loop.h"

int main(void) {
    Game game;

    printf("Chess engine starting...\n\n");
    engineInit(64);

    GameConfig gameConfig;
    configureGame(&gameConfig);

    //-------------------------------------------------

    engineNewGame(&game);
    gameLoop(&game, &gameConfig);

    //-------------------------------------------------

    engineShutdown();
    return 0;
}