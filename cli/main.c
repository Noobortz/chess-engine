#include <stdio.h>
#include <string.h>
#include "position/game.h"
#include "io/game_io.h"
#include "api/engine.h"
#include "game_loop.h"

#include "position/draw.h"
#include "debug/debug_funcs.h"
#include "debug/perft.h"

int main(void) {
    Game game;

    printf("Chess engine starting...\n\n");
    engineInit(64);

    GameConfig gameConfig;
    configureGame(&gameConfig);

    //-------------------------------------------------

    //loadGame(&game, PROJECT_ROOT "/" POSITIONS_FOLDER "/" "input.fen");
    engineNewGame(&game);

    /*printBoard(&game.board);
    printf("%s", (isInsufficientMaterial(&game)) ? "true" : "false");*/

    gameLoop(&game, &gameConfig);
    //searchTest(6);

    //-------------------------------------------------

    engineShutdown();
    return 0;
}