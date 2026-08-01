#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include "game.h"
#include "attack.h"
#include "notation.h"
#include "fen.h"
#include "move_gen.h"

#define MAX_STR_LENGTH 256

typedef struct {
    char name[MAX_STR_LENGTH];
    char position[MAX_FEN_LENGTH];
    int depth;
    uint64_t expected;
} PerftTest;

typedef struct {
    char id[MAX_STR_LENGTH];
    char position[MAX_FEN_LENGTH];

    int bestMoveCount;
    char bestMoves[MAX_MOVE_COUNT][MAX_SAN_LENGTH];
} SearchTest;


// Board Debug
void printBoard(const Board *b);
void printBitboard(Bitboard bb);
void printAllBitboards(const Game *g);

// Game Debug
void printGameState(const Game *g);

// Move Debug
void printMove(const Move *m);
void printMoveList(const Move *moveList, int moveCount);
void printMoveListSAN(Game *g, const Move *moveList, int moveCount);

// Perft Debug
void perftTest(void);

// Search Debug
void searchTest(int depth);
void printSearch(Game *g, int depth);


static inline void printIsAttacked(const Game *g, Square sq, PieceColor bySide) {
    printf("%s is %s by %s\n", squareToASCII[sq], (isSquareAttacked(g, sq, bySide)) ? "attacked" : "not attacked", (bySide == WHITE) ? "White" : "Black");
}

static inline void printInCheck(const Game *g, PieceColor side) {
    printf("%s %s in check\n", (side == WHITE) ? "White King" : "Black King", (inCheck(g, side)) ? "is" : "is not");
}

#endif