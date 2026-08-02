#ifndef GAME_H
#define GAME_H

#include "board/board.h"
#include "board/move.h"

#define MAX_PLY 256

typedef struct {
    Move move;

    int castling;
    Square enPassant;
    int halfmove;
    int fullmove;
} Undo;

typedef struct {
    Board board;

    PieceColor turn;
    
    int castling;
    Square enPassantSq;

    int halfmove;
    int fullmove;
    
    Undo history[MAX_PLY];
    int ply;
} Game;

typedef enum {
    POSITION_NORMAL,
    POSITION_CHECK,
    POSITION_CHECKMATE,
    POSITION_STALEMATE
} PositionStatus;

void clearGame(Game *g);
void initGame(Game *g);

bool loadGame(Game *g, const char *FENFile);
bool saveGame(const Game *g, const char *FENFile);

void makeMove(Game *g, const Move *m);
void unmakeMove(Game *g);

PositionStatus getPositionStatus(Game *g);

#endif