#ifndef FEN_H
#define FEN_H

// -----------------------------------------------

#include <stdbool.h>
#include "position/game.h"
#include "position/board.h"

#define MAX_FILE_LENGTH 256
#define MAX_FEN_LENGTH 126

// -----------------------------------------------

bool saveToFile(const char *fen, const char *FENFile);
bool buildFEN(const Game *g, char *fen);

bool loadFEN(Game *g, const char *fen);

// -----------------------------------------------

#endif