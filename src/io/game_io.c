#include <stdio.h>
#include "io/game_io.h"
#include "io/fen.h"
#include "util/str_utils.h"

bool loadGame(Game *g, const char *FENFile) {
    if (g == NULL || FENFile == NULL) {
        return false;
    }

    clearGame(g);

    FILE *fp = fopen(FENFile, "r");

    if (fp == NULL) {
        return false;
    }

    char FEN[MAX_FEN_LENGTH];
    if (fgets(FEN, sizeof(FEN), fp) == NULL) {
        fclose(fp);
        return false;
    }

    cleanString(FEN);

    if (!loadFEN(g, FEN)) {
        fclose(fp);
        return false;
    }

    fclose(fp);
    return true;
}


bool saveGame(const Game *g, const char *FENFile) {
    if (g == NULL || FENFile == NULL) {
        return false;
    }

    char fen[MAX_FEN_LENGTH];
    if (!buildFEN(g, fen)) {
        return false;
    }

    if (!saveToFile(fen, FENFile)) {
        return false;
    }

    return true;
}