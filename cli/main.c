#include <stdio.h>
#include <string.h>
#include "game.h"
#include "fen.h"
#include "move_gen.h"
#include "attack.h"
#include "notation.h"
#include "debug.h"

int main(void) {
    initAttackTables();
    printf("Chess engine starting...\n\n");

    Game game;
    //loadGame(&game, PROJECT_ROOT "/saved_games/input.fen");
    initGame(&game);
    printBoard(&game.board);

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = 0;

    generateMoves(&game, moveList, &moveCount);

    printMoveList(moveList, moveCount);

    return 0;
}