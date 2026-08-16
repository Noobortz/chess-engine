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

#include "api/engine.h"

int main(void) {
    Game game;

    printf("Chess engine starting...\n\n");
    engineInit(64);

    //-------------------------------------------------

    //loadGame(&game, PROJECT_ROOT "/" POSITIONS_FOLDER "/" "kiwipete.fen");
    engineNewGame(&game);

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = engineGetLegalMoves(&game, moveList);

    printMoveList(moveList, moveCount);

    printBoard(&game.board);

    //-------------------------------------------------

    engineShutdown();
    return 0;
}