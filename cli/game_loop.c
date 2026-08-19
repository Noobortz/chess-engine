#include <stdio.h>
#include <string.h>
#include "game_loop.h"
#include "parser.h"
#include "engine.h"
#include "player.h"
#include "util/bit_funcs.h"
#include "util/str_utils.h"
#include "movegen/move_gen.h"
#include "debug/debug_funcs.h"

static inline Player getCurrentPlayer(const Game *g, Player p1, Player p2);

static inline Player getCurrentPlayer(const Game *g, Player p1, Player p2);
static PlayerAction getHumanMove(Game *g, Move *m);
static bool getEngineMove(Game *g, Difficulty diff, Move *m);

static void getDiff(EngineConfig *config);
static bool parseDiff(const char *input, Difficulty *diff);

static void pickSide(Player *p1, Player *p2);
static bool parseSide(const char *input, PieceColor *sideP1);


void gameLoop(Game *g) {
    EngineConfig config;
    Player p1 = {PLAYER_HUMAN,  NO_COLOR};
    Player p2 = {PLAYER_ENGINE, NO_COLOR};

    //-------------------------------------------------

    getDiff(&config);
    putchar('\n');

    pickSide(&p1, &p2);
    putchar('\n');

    //-------------------------------------------------

    Move move = NO_MOVE;

    while (1) {
        printf("Turn: %s\n", (g->sideToMove == WHITE) ? "WHITE" : "BLACK");
        printBoard(&g->board);

        //-------------------------------------------------

        PositionStatus status = engineGetPositionStatus(g);

        if (status == POSITION_CHECKMATE) {
            printf("Checkmate!\n");
            printf("%s wins!\n", (flipColor(g->sideToMove) == WHITE) ? "White" : "Black");
            break;
        } else if (status == POSITION_STALEMATE) {
            printf("Stalemate!\n");
            printf("It's a draw!\n");
            break;
        } else if (status == POSITION_DRAW) {
            printf("It's a draw!\n");
            break;
        } else if (status == POSITION_CHECK) {
            printf("Check!\n");
            break;
        }

        putchar('\n');

        //-------------------------------------------------

        Player currentPlayer = getCurrentPlayer(g, p1, p2);

        //-------------------------------------------------

        if (currentPlayer.type == PLAYER_HUMAN) {
            PlayerAction action = getHumanMove(g, &move);

            if (action == MOVE_RESULT_COMMAND) {
                continue;
            } 
            
            else if (action == MOVE_RESULT_QUIT) {
                printf("End session.\n");
                break;
            }
        } 
        
        else {
            if (!getEngineMove(g, config.diff, &move)) {
                printf("End session.\n");
                break;
            }
        }

        engineMakeMove(g, move);
    }
}


static inline Player getCurrentPlayer(const Game *g, Player p1, Player p2) {
    return (p1.side == g->sideToMove) ? p1 : p2;
}


static PlayerAction getHumanMove(Game *g, Move *m) {
    char input[MAX_INPUT_LENGTH];

    //-------------------------------------------------

    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            return MOVE_RESULT_QUIT;
        }

        cleanString(input);

        putchar('\n');

        //-------------------------------------------------

        if (!strcmp(input, "quit")) {
            return MOVE_RESULT_QUIT;
        } 
        
        else if (!strcmp(input, "new")) {
            engineNewGame(g);
            return MOVE_RESULT_COMMAND;
        } 
        
        else if (!strcmp(input, "undo")) {
            engineUndoMove(g);
            engineUndoMove(g);
            return MOVE_RESULT_COMMAND;
        } 
        
        else {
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

            *m = move;
        }

        break;
    }

    return MOVE_RESULT_MOVE;
}


static bool getEngineMove(Game *g, Difficulty diff, Move *m) {
    return engineSearchBestMove(g, diff, m);
}


static void getDiff(EngineConfig *config) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select difficulty (easy/medium/hard): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseDiff(input, &config->diff)) {
            break;
        }

        printf("Invalid difficulty.\n\n");
    }
}


static bool parseDiff(const char *input, Difficulty *diff) {
    if (!strcmp(input, "easy")) {
        *diff = DIFF_EASY;
        return true;
    }
    
    if (!strcmp(input, "medium")) {
        *diff = DIFF_MEDIUM;
        return true;
    }
    
    if (!strcmp(input, "hard")) {
        *diff = DIFF_HARD;
        return true;
    }

    return false;
}


static void pickSide(Player *p1, Player *p2) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select P1's side (white/black): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseSide(input, &p1->side)) {
            p2->side = (p1->side == WHITE) ? BLACK : WHITE;
            break;
        }

        printf("Invalid side.\n\n");
    }
}


static bool parseSide(const char *input, PieceColor *sideP1) {
    if (!strcmp(input, "white")) {
        *sideP1 = WHITE;
        return true;
    }

    if (!strcmp(input, "black")) {
        *sideP1 = BLACK;
        return true;
    }

    return false;
}