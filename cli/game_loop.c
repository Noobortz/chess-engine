#include <stdio.h>
#include <string.h>
#include "game_loop.h"
#include "parser.h"
#include "engine.h"
#include "player.h"
#include "util/bit_funcs.h"
#include "util/utils.h"
#include "movegen/move_gen.h"
#include "debug/debug_funcs.h"

static inline Player getCurrentPlayer(const Game *g, const GameConfig *config);
static PlayerInput getHumanInput(Game *g, Move *m);
static bool getEngineMove(Game *g, int depth, uint64_t timeLimit, Move *m);

static void pickGameMode(GameConfig *gameConfig);
static bool parseGameMode(const char *input, GameMode *gameMode);
static void getGameMode(GameConfig *gameConfig);

static void getDiff(int *depth);

static void pickSide(Player *p1, Player *p2);
static bool parseSide(const char *input, PieceColor *sideP1);


void gameLoop(Game *g) {
    GameConfig gameConfig;

    //-------------------------------------------------

    getGameMode(&gameConfig);

    //-------------------------------------------------

    Move move = NO_MOVE;

    while (1) {
        printf("Turn: %s\n", (g->sideToMove == WHITE) ? "WHITE" : "BLACK");
        printBoard(&g->board);

        //-------------------------------------------------
        
        PositionStatus status = engineGetPositionStatus(g);

        if (status == POSITION_CHECKMATE) {
            printf("Checkmate - %s wins!\n", (flipColor(g->sideToMove) == WHITE) ? "White" : "Black");
            break;
        }
        
        else if (status == POSITION_STALEMATE) {
            printf("Draw - Stalemate!\n");
            break;
        }
        
        else if (status == POSITION_DRAW) {
            printf("Draw - ");

            switch (getDrawReason(g)) {
                case DRAW_INSUFFICIENT_MATERIAL:
                    printf("Insufficient material");
                    break;
                    
                case DRAW_FIFTY_MOVE:
                    printf("Fifty-move rule");
                    break;

                case DRAW_SEVENTY_FIVE_MOVE:
                    printf("Seventyfive-move rule");
                    break;

                case DRAW_THREEFOLD_REPETITION:
                    printf("Threefold repetition");
                    break;

                case DRAW_FIVEFOLD_REPETITION:
                    printf("Fivefold repetition");
                    break;

                case DRAW_NONE:
                    break;
            }
        
            printf("!\n");
            break;
        }
        
        if (status == POSITION_CHECK) {
            printf("Check!\n");
        }

        putchar('\n');

        //-------------------------------------------------

        Player currentPlayer = getCurrentPlayer(g, &gameConfig);

        //-------------------------------------------------

        if (currentPlayer.playerConfig.type == PLAYER_HUMAN) {
            PlayerInput action = getHumanInput(g, &move);

            if (
                action != INPUT_MOVE &&
                action != INPUT_QUIT
            ) {
                continue;
            } 
            
            else if (action == INPUT_QUIT) {
                printf("End session.\n");
                break;
            }
        } 
        
        else {
            if (!getEngineMove(g, currentPlayer.playerConfig.depth, 10000, &move)) {
                printf("End session.\n");
                break;
            }
        }

        engineMakeMove(g, move);
    }
}


static inline Player getCurrentPlayer(const Game *g, const GameConfig *config) {
    return (config->p1.side == g->sideToMove) ? config->p1 : config->p2;
}


static PlayerInput getHumanInput(Game *g, Move *m) {
    char input[MAX_INPUT_LENGTH];

    //-------------------------------------------------

    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            return INPUT_QUIT;
        }

        cleanString(input);

        //-------------------------------------------------

        if (strcmp(input, "quit") == 0) {
            return INPUT_QUIT;
        } 
        
        else if (strcmp(input, "new") == 0) {
            engineNewGame(g);
            return INPUT_NEW;
        } 
        
        else if (strcmp(input, "undo") == 0) {
            engineUndoMove(g);
            engineUndoMove(g);
            return INPUT_UNDO;
        }

        else if (strncmp(input, "fen ", 4) == 0) {
            const char *fen = input + 4;

            if (!engineLoadFEN(g, fen)) {
                printf("Invalid FEN.\n\n");
                continue;
            }

            return INPUT_FEN;
        }
        
        else {
            Square from;
            Square to;
            PieceType promoType;

            if (!parseMove(input, &from, &to, &promoType)) {
                printf("Invalid input.\n\n");
                continue;
            }

            Move moveList[MAX_MOVE_COUNT];
            int moveCount = engineGetLegalMoves(g, moveList);

            Move move;
            if (!findMove(moveList, moveCount, from, to, promoType, &move)) {
                printf("Illegal move.\n\n");
                continue;
            }

            *m = move;
        }

        break;
    }

    return INPUT_MOVE;
}


static bool getEngineMove(Game *g, int depth, uint64_t timeLimit, Move *m) {
    return engineSearchBestMove(g, depth, timeLimit, m);
}


static void getGameMode(GameConfig *gameConfig) {
    pickGameMode(gameConfig);

    // PvP --------------------------------------------
    if (gameConfig->gameMode == GAME_MODE_PVP) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = BLACK
        };
    }
    
    // PvE --------------------------------------------
    else if (gameConfig->gameMode == GAME_MODE_PVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_HUMAN, 0}, 
            .side         = NO_COLOR
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = NO_COLOR
        };

        getDiff(&gameConfig->p2.playerConfig.depth);
        putchar('\n');

        pickSide(&gameConfig->p1, &gameConfig->p2);
        putchar('\n');
    } 
    
    // EvE --------------------------------------------
    else if (gameConfig->gameMode == GAME_MODE_EVE) {
        gameConfig->p1 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = WHITE
        };

        gameConfig->p2 = (Player){
            .playerConfig = (PlayerConfig){PLAYER_ENGINE, 0}, 
            .side         = BLACK
        };

        printf("P1 config:\n");
        getDiff(&gameConfig->p1.playerConfig.depth);
        putchar('\n');

        printf("P2 config:\n");
        getDiff(&gameConfig->p2.playerConfig.depth);
        putchar('\n');
    }
}


static void pickGameMode(GameConfig *gameConfig) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select game mode (pvp/pve/eve): ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        if (parseGameMode(input, &gameConfig->gameMode)) {
            break;
        }

        printf("Invalid game mode.\n\n");
    }
}


static bool parseGameMode(const char *input, GameMode *gameMode) {
    if (!strcmp(input, "pvp")) {
        *gameMode = GAME_MODE_PVP;
        return true;
    }
    
    if (!strcmp(input, "pve")) {
        *gameMode = GAME_MODE_PVE;
        return true;
    }

    if (!strcmp(input, "eve")) {
        *gameMode = GAME_MODE_EVE;
        return true;
    }

    return false;
}


static void getDiff(int *depth) {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        printf("Select difficulty: ");

        if (!fgets(input, sizeof(input), stdin)) {
            return;
        }

        cleanString(input);

        int tempDepth = (int)strtol(input, NULL, 10);
        if (tempDepth > 0) {
            *depth = tempDepth;
            break;
        }

        printf("Invalid difficulty.\n\n");
    }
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