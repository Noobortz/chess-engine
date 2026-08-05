#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "io/fen.h"
#include "position/game.h"
#include "position/board.h"
#include "util/bit_funcs.h"
#include "io/notation.h"
#include "position/types.h"
#include "position/zobrist.h"

static void extractPiecePlacement(const Board *b, char *piecePlacement);
static void extractCastleRights(const Game *g, char *castleRights);

static bool validatePiecePlacement(Board *b, const char *str);
static bool validateTurn(Game *g, const char *str);
static bool validateCastleRights(Game *g, const char *str);
static bool validateEnPassant(Game *g, const char *str);
static bool validateHalfmove(Game *g, const char *str);
static bool validateFullmove(Game *g, const char *str);

bool saveToFile(const char *content, const char *filename) {
    if (content == NULL || filename == NULL) {
        return false;
    }

    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        return false;
    }

    if (fprintf(fp, "%s\n", content) < 0) {
        fclose(fp);
        return false;
    }

    fclose(fp);
    return true;
}


bool buildFEN(const Game *g, char *fen) {
    if (g == NULL || fen == NULL) {
        return false;
    }

    char piecePlacement[80];
    extractPiecePlacement(&g->board, piecePlacement);

    char sideToMove = (g->sideToMove == WHITE) ? 'w' : 'b';

    char castleRights[5];
    extractCastleRights(g, castleRights);

    const char *enPassantSq = squareToASCII[g->enPassantSq];

    char halfmoveClock[6];
    snprintf(halfmoveClock, 6, "%d", g->halfmoveClock);

    char fullmoveNumber[6];
    snprintf(fullmoveNumber, 6, "%d", g->fullmoveNumber);

    int result = snprintf(fen, MAX_FEN_LENGTH, "%s %c %s %s %s %s", piecePlacement, sideToMove, castleRights, enPassantSq, halfmoveClock, fullmoveNumber);

    if (result < 0 || result >= MAX_FEN_LENGTH) {
        return false;
    }

    return true;
}


static void extractPiecePlacement(const Board *b, char *piecePlacement) {
    int i = 0;
    int emptyCount = 0;

    for (int rank = 7; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {
            Square sq = rank * 8 + file;
            Piece p = getPiece(b, sq);
            
            if (!isSamePiece(p, NO_PIECE)) { 
                if (emptyCount > 0) {
                    piecePlacement[i++] = '0' + (char)emptyCount;
                    emptyCount = 0;
                }
                piecePlacement[i++] = pieceToASCII(p);
            } else {
                emptyCount++;
            }
        }

        if (emptyCount > 0) {
            piecePlacement[i++] = '0' + (char)emptyCount;
            emptyCount = 0;
        }

        if (rank > 0) {
            piecePlacement[i++] = '/';
        }
    }

    piecePlacement[i] = '\0';
}


static void extractCastleRights(const Game *g, char *castleRights) {
    int i = 0;

    if (g->castleRights & CASTLE_WK) {
        castleRights[i++] = 'K';
    }

    if (g->castleRights & CASTLE_WQ) {
        castleRights[i++] = 'Q';
    }

    if (g->castleRights & CASTLE_BK) {
        castleRights[i++] = 'k';
    }

    if (g->castleRights & CASTLE_BQ) {
        castleRights[i++] = 'q';
    }

    if (i == 0) {
        castleRights[i++] = '-';
    }

    castleRights[i] = '\0';
}


bool loadFEN(Game *g, const char *fen) {
    if (fen == NULL) {
        return false;
    }

    Game tempGame;
    clearGame(&tempGame);

    char buffer[MAX_FEN_LENGTH];

    if (strlen(fen) >= sizeof(buffer)) {
        return false;
    }

    strcpy(buffer, fen);

    char *pFEN = buffer;

    char* fields[6];
    int fieldCount = 0;

    fields[fieldCount++] = pFEN;

    while (*pFEN) {
        if (*pFEN == ' ') {
            if (pFEN[1] == ' ' || pFEN[1] == '\0') {
                return false;
            }

            *pFEN = '\0';

            if (fieldCount >= 6) {
                return false;
            }

            fields[fieldCount++] = pFEN + 1;
        }
        pFEN++;
    } 

    if (fieldCount != 6) {
        return false;
    }

    if (!validatePiecePlacement(&tempGame.board, fields[0])) {
        return false;
    }

    if (!validateTurn(&tempGame, fields[1])) {
        return false;
    }

    if (!validateCastleRights(&tempGame, fields[2])) {
        return false;
    }

    if (!validateEnPassant(&tempGame, fields[3])) {
        return false;
    }

    if (!validateHalfmove(&tempGame, fields[4])) {
        return false;
    }

    if (!validateFullmove(&tempGame, fields[5])) {
        return false;
    }

    tempGame.positionHash = generateHash(&tempGame);

    *g = tempGame;

    return true;
}


static bool validatePiecePlacement(Board *b, const char *str) {
    const char *pStr = str;
    int rank = 1;
    int rankSum = 0;
    Square curSq = (8 - rank) * 8;

    while (*pStr) {
        if (*pStr == '/') {
            if (rankSum != 8) {
                return false;
            }

            rankSum = 0;
            rank++;
            curSq = (8 - rank) * 8;
        } 
        else if (*pStr >= '1' && *pStr <= '8') {
            int emptyNum = (int)*pStr - '0';

            curSq += emptyNum;
            rankSum += emptyNum;
        } 
        else if (strchr("PNBRQKpnbrqk", *pStr) != NULL) {
            Piece p = ASCIIToPiece[(unsigned char)*pStr];

            setPiece(b, curSq, p);

            curSq++;
            rankSum++;
        } 
        else {
            return false;
        }

        if (rank > 8 || rankSum > 8) {
            return false;
        }

        pStr++;
    }

    if (rank != 8 || rankSum != 8) {
        return false;
    }
    
    return true;
}


static bool validateTurn(Game *g, const char *str) {
    if (str == NULL || strlen(str) != 1) {
        return false;
    }

    if (*str == 'w') {
        g->sideToMove = WHITE;
    } 
    else if (*str == 'b') {
        g->sideToMove = BLACK;
    } 
    else {
        return false;
    }

    return true;
}


static bool validateCastleRights(Game *g, const char *str) {
    if (str == NULL) {
        return false;
    }

    int castlingFlags = 0;
    const char *pStr = str;
    int count = 0;

    if (str[0] == '-' && str[1] == '\0') {
        g->castleRights = CASTLE_NONE;
        return true;
    }

    while (*pStr) {
        count++;
        if (*pStr == '-') {
            return false;
        }

        if (*pStr == 'K') {
            if (castlingFlags & CASTLE_WK) {
                return false;
            }
            castlingFlags |= CASTLE_WK;
        } 
        else if (*pStr == 'Q') {
            if (castlingFlags & CASTLE_WQ) {
                return false;
            }
            castlingFlags |= CASTLE_WQ;
        } 
        else if (*pStr == 'k') {
            if (castlingFlags & CASTLE_BK) {
                return false;
            }
            castlingFlags |= CASTLE_BK;
        } 
        else if (*pStr == 'q') {
            if (castlingFlags & CASTLE_BQ) {
                return false;
            }

            castlingFlags |= CASTLE_BQ;
        } 
        else {
            return false;
        }

        pStr++;
    }

    if (count < 1 || count > 4) {
        return false;
    }

    g->castleRights = castlingFlags;
    return true;
}


static bool validateEnPassant(Game *g, const char *str) {
    if (str == NULL || *str == '\0') {
        return false;
    }

    if (str[0] == '-' && str[1] == '\0') {
        g->enPassantSq = NO_SQUARE;
        return true;
    }

    if (strlen(str) != 2) {
        return false;
    }

    if ((str[0] < 'a' || str[0] > 'h') || 
        (str[1] < '1' || str[1] > '8')) {
            return false;
    }

    int file = str[0] - 'a';
    int rank = str[1] - '1';

    g->enPassantSq = rank * 8 + file;
    return true;
}


static bool validateHalfmove(Game *g, const char *str) {
    if (str == NULL || *str == '\0') {
        return false;
    }

    const char *pStr = str;

    while (*pStr) {
        if (!isdigit(*pStr)) {
            return false;
        }
        pStr++;
    }

    long halfmoveClock = strtol(str, NULL, 10);
    if (halfmoveClock < 0) {
        return false;
    }

    g->halfmoveClock = (int)halfmoveClock;
    return true;
}


static bool validateFullmove(Game *g, const char *str) {
    if (str == NULL || *str == '\0') {
        return false;
    }

    const char *pStr = str;

    while (*pStr) {
        if (!isdigit(*pStr)) {
            return false;
        }
        pStr++;
    }

    long fullmoveNumber = strtol(str, NULL, 10);
    if (fullmoveNumber < 1) {
        return false;
    }

    g->fullmoveNumber = (int)fullmoveNumber;
    return true;
}


void cleanString(char *str) {
    if (str == NULL) {
        return;
    }

    str[strcspn(str, "\r\n")] = '\0';

    char *start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }

    int length = (int)strlen(str);
    if (length == 0) {
        return;
    }

    char *end = str + length - 1;
    while (end >= str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}