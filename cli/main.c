#include <stdio.h>
#include <string.h>
#include "position/game.h"
#include "io/game_io.h"
#include "api/engine.h"
#include "game_loop.h"

int main(void) {
    Game game;

    printf("Chess engine starting...\n\n");
    engineInit(64);

    //-------------------------------------------------

    loadGame(&game, PROJECT_ROOT "/" POSITIONS_FOLDER "/" "input.fen");
    //engineNewGame(&game);

    gameLoop(&game);

    //-------------------------------------------------

    engineShutdown();
    return 0;
}