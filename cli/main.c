#include <stdio.h>
#include <string.h>
#include "game.h"
#include "fen.h"
#include "move_gen.h"
#include "attack_bb.h"
#include "notation.h"
#include "debug.h"

int main(void) {
    initAttackTables();
    printf("Chess engine starting...\n\n");

    Game game;
    loadGame(&game, "./saved_games/input.fen");

    printBoard(&game.board);

    Color side = WHITE;
    //Color side = BLACK;

    printInCheck(&game, side);

    return 0;
}