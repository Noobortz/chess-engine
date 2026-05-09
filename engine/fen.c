#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "fen.h"
#include "game.h"
#include "board.h"
#include "bitboard.h"
#include "notation.h"
#include "types.h"

#define FEN_LENGTH 126

static bool buildFEN(const Game *g, char *fen);
static void extractPiecePlacement(const Board *b, char *piecePlacement);
static void extractCastleRights(const Game *g, char *castling);
static bool saveToFile(const char *fen, const char *FENFile);

static bool parseFEN(Game *g, const char *FEN);
static bool validatePiecePlacement(Board *b, const char *str);
static bool validateTurn(Game *g, const char *str);
static bool validateCastleRights(Game *g, const char *str);
static bool validateEnPassant(Game *g, const char *str);
static bool validateHalfmove(Game *g, const char *str);
static bool validateFullmove(Game *g, const char *str);

static void cleanString(char *str);


bool saveFEN(const Game *g, const char *FENFile) {
    if (g == NULL || FENFile == NULL) {
        return false;
    }

    char fen[FEN_LENGTH];
    if (!buildFEN(g, fen)) {
        return false;
    }

    if (!saveToFile(fen, FENFile)) {
        return false;
    }

    return true;
}


static bool buildFEN(const Game *g, char *fen) {
    if (g == NULL || fen == NULL) {
        return false;
    }

    char piecePlacement[80];
    extractPiecePlacement(&g->board, piecePlacement);

    char turn = (g->turn == WHITE) ? 'w' : 'b';

    char castling[5];
    extractCastleRights(g, castling);

    const char *enPassant = squareToASCII[g->enPassantSq];

    char halfmove[6];
    snprintf(halfmove, 6, "%d", g->halfmove);

    char fullmove[6];
    snprintf(fullmove, 6, "%d", g->fullmove);

    int result = snprintf(fen, FEN_LENGTH, "%s %c %s %s %s %s", piecePlacement, turn, castling, enPassant, halfmove, fullmove);

    if (result < 0 || result >= FEN_LENGTH) {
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
            Piece p = b->board[sq];
            
            if (!isNoPiece(p)) { 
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


static void extractCastleRights(const Game *g, char *castling) {
    int i = 0;

    if (g->castling & CASTLE_WK) {
        castling[i++] = 'K';
    }

    if (g->castling & CASTLE_WQ) {
        castling[i++] = 'Q';
    }

    if (g->castling & CASTLE_BK) {
        castling[i++] = 'k';
    }

    if (g->castling & CASTLE_BQ) {
        castling[i++] = 'q';
    }

    if (i == 0) {
        castling[i++] = '-';
    }

    castling[i] = '\0';
}


static bool saveToFile(const char *fen, const char *FENFile) {
    if (fen == NULL || FENFile == NULL) {
        return false;
    }

    FILE *fFEN = fopen(FENFile, "w");

    if (fFEN == NULL) {
        return false;
    }

    if(fprintf(fFEN, "%s\n", fen) < 0) {
        fclose(fFEN);
        return false;
    }

    fclose(fFEN);
    return true;
}


bool loadFEN(Game *g, const char *FENFile) {
    if (g == NULL || FENFile == NULL) {
        return false;
    }

    FILE *fFEN = fopen(FENFile, "r");

    if (fFEN == NULL) {
        return false;
    }

    char tempFEN[FEN_LENGTH];
    if (fgets(tempFEN, sizeof(tempFEN), fFEN) == NULL) {
        fclose(fFEN);
        return false;
    }

    cleanString(tempFEN);

    bool result = parseFEN(g, tempFEN);

    fclose(fFEN);
    return result;
}


static bool parseFEN(Game *g, const char *FEN) {
    if (FEN == NULL) {
        return false;
    }

    Game tempGame;
    clearGame(&tempGame);

    char buffer[FEN_LENGTH];

    if (strlen(FEN) >= sizeof(buffer)) {
        return false;
    }

    strcpy(buffer, FEN);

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
        g->turn = WHITE;
    } 
    else if (*str == 'b') {
        g->turn = BLACK;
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
        g->castling = CASTLE_NONE;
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

    g->castling = castlingFlags;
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

    long halfmove = strtol(str, NULL, 10);
    if (halfmove < 0) {
        return false;
    }

    g->halfmove = (int)halfmove;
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

    long fullmove = strtol(str, NULL, 10);
    if (fullmove < 1) {
        return false;
    }

    g->fullmove = (int)fullmove;
    return true;
}


static void cleanString(char *str) {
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