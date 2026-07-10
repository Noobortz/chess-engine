#include <stdio.h>
#include <string.h>
#include "game.h"
#include "fen.h"
#include "move_gen.h"
#include "attack.h"
#include "perft.h"
#include "debug.h"
#include "eval.h"

int main(void) {
    initAttackTables();
    printf("Chess engine starting...\n\n");


    Game game;
    loadGame(&game, PROJECT_ROOT "/saved_games/input.fen");
    //initGame(&game);

    printBoard(&game.board);

    printf("score = %d", evaluate(&game));

    return 0;
}