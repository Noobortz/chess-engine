#include <stdio.h>
#include <string.h>
#include "game.h"
#include "fen.h"
#include "move_gen.h"
#include "attack.h"
#include "perft.h"
#include "debug.h"
#include "eval.h"
#include "search.h"

#define FILENAME "input"

int main(void) {
    initAttackTables();
    printf("Chess engine starting...\n\n");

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