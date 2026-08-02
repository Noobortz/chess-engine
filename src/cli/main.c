#include <stdio.h>
#include <string.h>
#include "board/game.h"
#include "io/fen.h"
#include "movegen/move_gen.h"
#include "debug/perft.h"
#include "debug/debug_funcs.h"
#include "search/search.h"
#include "board/zobrist.h"

#define FILENAME "input"

int main(void) {
    initAttackTables();
    printf("Chess engine starting...\n\n");

    //initZobrist();

    /*Game game;

    loadGame(&game, PROJECT_ROOT "/positions/" FILENAME ".fen");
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