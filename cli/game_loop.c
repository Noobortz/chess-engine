#include <stdio.h>
#include <string.h>
#include "game_loop.h"
#include "parser.h"
#include "api/engine.h"
#include "util/bit_funcs.h"
#include "util/str_utils.h"
#include "movegen/move_gen.h"
#include "debug/debug_funcs.h"

void gameLoop(Game *g) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Turn: %s\n", (g->sideToMove == WHITE) ? "WHITE" : "BLACK");
        printBoard(&g->board);

        //-------------------------------------------------

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        cleanString(input);

        //-------------------------------------------------

        if (!strcmp(input, "quit")) {
            break;
        } else if (!strcmp(input, "new")) {
            engineNewGame(g);
        } else if (!strcmp(input, "undo")) {
            engineUndoMove(g);
        } else {
            Square from;
            Square to;
            PieceType promoType;

            if (!parseMove(input, &from, &to, &promoType)) {
                printf("Invalid input.\n");
                continue;
            }

            Move moveList[MAX_MOVE_COUNT];
            int moveCount = engineGetLegalMoves(g, moveList);

            Move move;
            if (!findMove(moveList, moveCount, from, to, promoType, &move)) {
                printf("Illegal move.\n");
                continue;
            }

            engineMakeMove(g, move);
        }
    }
}