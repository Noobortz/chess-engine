#include <stdio.h>
#include <string.h>
#include "game.h"
#include "fen.h"
#include "move_gen.h"
#include "attack.h"
#include "notation.h"
#include "debug.h"

int main(void) {
    printf("Chess engine starting...\n\n");

    Game game;
    loadGame(&game, "./saved_games/input.fen");

    initGame(&game);
    printBoard(&game.board);

    /**Move moveList[MAX_MOVE_COUNT] = {0};
    int moveCount = generateMoves(&game, moveList);
    printMoveList(moveList, moveCount);**/

    saveGame(&game, "./saved_games/output.fen");
    loadGame(&game, "./saved_games/output.fen");
    printBoard(&game.board);

    /**for (int i = 0; i < 12; i++) {
        printBitboard(game.board.bitboards[7]);
    }**/
    
    return 0;
}