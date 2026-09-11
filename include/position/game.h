#ifndef GAME_H
#define GAME_H

// -----------------------------------------------

#include "position/board.h"
#include "position/move.h"
#include "position/types.h"

#define MAX_PLY 256

// -----------------------------------------------

typedef struct {
    Move move;

    int castleRights;
    Square enPassantSq;

    int halfmoveClock;
    int fullmoveNumber;

    ZobristHash positionHash;
} Undo;

typedef struct {
    Board board;

    PieceColor sideToMove;
    int castleRights;
    Square enPassantSq;

    int halfmoveClock;
    int fullmoveNumber;
    
    Undo positionHistory[MAX_PLY];
    int ply;

    ZobristHash positionHash;
} Game;

// -----------------------------------------------

void clearGame(Game *g);
void initGame(Game *g);

void makeMove(Game *g, Move m);
void unmakeMove(Game *g);

// -----------------------------------------------

#endif