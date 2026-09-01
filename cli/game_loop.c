#include <stdio.h>
#include <string.h>
#include "game_loop.h"
#include "api/engine.h"
#include "session/player.h"
#include "util/utils.h"
#include "io/notation.h"

//-------------------------------------------------

static void cliPrintBoard(const Board *b);

static bool printPositionStatus(Game *g);

static inline Player *getCurrentPlayer(const Game *g, GameConfig *gameConfig);

static PlayerInput getHumanInput(Game *g, GameConfig *gameConfig, Move *m);
static inline void resetPlayerTime(GameConfig *gameConfig);

static bool parseMove(const char *input, Square *from, Square *to, PieceType *promoType);
static bool findMove(const Move moveList[], int moveCount, Square from, Square to, PieceType promoType, Move *m);

static bool getEngineMove(Game *g, int depth, uint64_t timeLimit, Move *m);

//-------------------------------------------------

void gameLoop(Game *g, GameConfig *gameConfig) {
    while (1) {
        printf("%s's turn\n", colorToStr(g->sideToMove));
        cliPrintBoard(&g->board);
        putchar('\n');

        //-------------------------------------------------
        
        if (!printPositionStatus(g)) {
            break;
        }

        //-------------------------------------------------

        Player *currentPlayer = getCurrentPlayer(g, gameConfig);

        //-------------------------------------------------

        uint64_t turnStartTime = getTimeMs();
        Move move = NO_MOVE;

        if (currentPlayer->playerConfig.type == PLAYER_HUMAN) {
            PlayerInput action = getHumanInput(g, gameConfig, &move);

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
        
        else if (currentPlayer->playerConfig.type == PLAYER_ENGINE) {
            uint64_t timeLimit = currentPlayer->remainingTime / ESTIMATED_MOVES_REMAINING;

            if (!getEngineMove(g, currentPlayer->playerConfig.depth, timeLimit, &move)) {
                printf("End session.\n");
                break;
            }
        }

        //-------------------------------------------------

        uint64_t elapsed = getTimeMs() - turnStartTime;

        if (currentPlayer->remainingTime <= elapsed) {
            currentPlayer->remainingTime = 0;
            printf("Out of time - %s wins!\n", colorToStr(flipColor(currentPlayer->side)));
            break;
        }

        currentPlayer->remainingTime -= elapsed;
        printf("%s's remaining time: %.1f s\n", colorToStr(currentPlayer->side), (double)(currentPlayer->remainingTime) / 1000.0);
        putchar('\n');

        //-------------------------------------------------

        engineMakeMove(g, move);

        //-------------------------------------------------

        currentPlayer->remainingTime += gameConfig->increment;
    }
}


static void cliPrintBoard(const Board *b) {
    for (int rank = 7; rank >= 0; rank--) {
        printf("%d  ", rank + 1);
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            printf("%c ", pieceToASCII(getPiece(b, sq)));
        }
        putchar('\n');
    }
    putchar('\n');
    printf("   a b c d e f g h");
    putchar('\n');
}


static bool printPositionStatus(Game *g) {
    switch (engineGetPositionStatus(g)) {
        case POSITION_CHECKMATE: {
            printf("Checkmate - %s wins!\n", colorToStr(flipColor(g->sideToMove)));
            return false;
        }

        case POSITION_STALEMATE: {
            printf("Draw - Stalemate!\n");
            return false;
        }

        case POSITION_DRAW: {
            printf("Draw - ");

            switch (engineGetDrawReason(g)) {
                case DRAW_INSUFFICIENT_MATERIAL: {
                    printf("Insufficient material");
                    break;
                }
                    
                case DRAW_FIFTY_MOVE: {
                    printf("Fifty-move rule");
                    break;
                }

                case DRAW_SEVENTY_FIVE_MOVE: {
                    printf("Seventyfive-move rule");
                    break;
                }

                case DRAW_THREEFOLD_REPETITION: {
                    printf("Threefold repetition");
                    break;
                }

                case DRAW_FIVEFOLD_REPETITION: {
                    printf("Fivefold repetition");
                    break;
                }

                case DRAW_NONE: {
                    break;
                }
            }
        
            printf("!\n");
            return false;
        }

        case POSITION_CHECK: {
            printf("Check!\n");
        }

        case POSITION_NORMAL: {
            break;
        }
    }

    putchar('\n');

    return true;
}


static inline Player *getCurrentPlayer(const Game *g, GameConfig *gameConfig) {
    return (gameConfig->p1.side == g->sideToMove) ? &gameConfig->p1 : &gameConfig->p2;
}


static PlayerInput getHumanInput(Game *g, GameConfig *gameConfig, Move *m) {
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
            resetPlayerTime(gameConfig);

            return INPUT_NEW;
        } 

        else if (strncmp(input, "fen ", 4) == 0) {
            const char *fen = input + 4;

            if (!engineLoadFEN(g, fen)) {
                printf("Invalid FEN.\n\n");
                continue;
            }

            resetPlayerTime(gameConfig);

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

            Move moveList[ENGINE_MAX_MOVE_COUNT];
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


static inline void resetPlayerTime(GameConfig *gameConfig) {
    gameConfig->p1.remainingTime = INITIAL_TIME;
    gameConfig->p2.remainingTime = INITIAL_TIME;
}


static bool parseMove(const char *input, Square *from, Square *to, PieceType *promoType) {
    // Validate length ---------------------------------
    size_t len = strlen(input);
    if (len != 4 && len != 5) {
        return false;
    }

    // Validate src/dest -------------------------------
    if (
        (input[0] < 'a' || input [0] > 'h') ||
        (input[1] < '1' || input [1] > '8') ||
        (input[2] < 'a' || input [2] > 'h') ||
        (input[3] < '1' || input [3] > '8')
    ) {
        return false;
    }

    // Validate promotion piece ------------------------
    if (len == 5) {
        if (
            input[4] != 'n' &&
            input[4] != 'b' &&
            input[4] != 'r' &&
            input[4] != 'q'
        ) {
            return false;
        }
    }

    // Parse -------------------------------------------
    *from = (Square)(input[0] - 'a' + (input[1] - '0' - 1) * 8);
    *to   = (Square)(input[2] - 'a' + (input[3] - '0' - 1) * 8);
    
    if (len == 5) {
        switch (input[4]) {
            case 'n': {
                *promoType = KNIGHT;
                break;
            }

            case 'b': {
                *promoType = BISHOP;
                break;
            }

            case 'r': {
                *promoType = ROOK;
                break;
            }

            case 'q': {
                *promoType = QUEEN;
                break;
            }
        }
    } else {
        *promoType = NO_TYPE;
    }

    return true;
}


static bool findMove(const Move moveList[], int moveCount, Square from, Square to, PieceType promoType, Move *m) {
    for (int i = 0; i < moveCount; i++) {
        Move move = moveList[i];

        if (from == move.from &&
            to == move.to &&
            promoType == move.promotion.type
        ) {
            *m = move;

            return true;
        }
    }

    return false;
}


static bool getEngineMove(Game *g, int depth, uint64_t timeLimit, Move *m) {
    return engineSearchBestMove(g, depth, timeLimit, m);
}