#include <stdio.h>
#include <string.h>
#include "position/game.h"
#include "io/game_io.h"
#include "movegen/move_gen.h"
#include "debug/perft.h"
#include "debug/debug_funcs.h"
#include "debug/search_test.h"
#include "search/search.h"
#include "position/zobrist.h"
#include "search/tt.h"

int main(void) {
    printf("Chess engine starting...\n\n");

    // initializations

    initAttackTables();
    initZobrist();
    ttInit(64);

    //-------------------------------------------------

    /*Game game;

    loadGame(&game, PROJECT_ROOT "/" POSITIONS_FOLDER "/" "kiwipete.fen");
    //initGame(&game);

    printBoard(&game.board);*/

    searchTest(6);

    ttFree();
    return 0;
}