#include <stdio.h>
#include <string.h>
#include "position/game.h"
#include "io/game_io.h"
#include "movegen/move_gen.h"
#include "debug/perft.h"
#include "debug/debug_funcs.h"
#include "search/search.h"
#include "position/zobrist.h"

int main(void) {
    initAttackTables();
    initZobrist();
    printf("Chess engine starting...\n\n");

    /*Game game;

    loadGame(&game, PROJECT_ROOT "/" POSITIONS_FOLDER "/" "input.fen");
    //initGame(&game);

    printBoard(&game.board);

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(&game, moveList);
    printMoveList(moveList, moveCount);
    printMoveListSAN(&game, moveList, moveCount);*/

    searchTest(6);

    perftTest();

    return 0;
}