#ifndef FEN_H
#define FEN_H

#include <stdbool.h>
#include "game.h"
#include "board.h"

#define MAX_FILE_LENGTH 256 

bool saveFEN(const Game *g, const char *FENFile);
bool loadFEN(Game *g, const char *FENFile);
void cleanString(char *str);

#endif