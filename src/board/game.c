#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "board/game.h"
#include "util/bit_funcs.h"
#include "board/board.h"
#include "io/fen.h"
#include "movegen/attack.h"
#include "movegen/move_gen.h"

static void saveUndo(const Game *g, const Move *m, Undo *u);
static void handleCapture(Game *g, const Move *m);
static void handleCastling(Game *g, const Move *m);
static void updateClocks(Game *g, const Move *m);
static void updateCastlingRights(Game *g, const Move *m);

static void revertCastling(Game *g, const Undo *prev);
static void revertCapture(Game *g, const Undo *prev);
static void revertState(Game *g, const Undo *prev);

void clearGame(Game *g) {
    clearBoard(&g->board);

    g->turn = WHITE;
    g->castling = CASTLE_NONE;
    g->enPassantSq = NO_SQUARE;
    g->halfmove = 0;
    g->fullmove = 1;

    memset(g->history, 0, sizeof(g->history));
    g->ply = 0;
}


void initGame(Game *g) {
    clearGame(g);

    initBoard(&g->board);

    g->turn = WHITE;
    g->castling = CASTLE_WK | CASTLE_WQ | CASTLE_BK | CASTLE_BQ;
    g->enPassantSq = NO_SQUARE;
    g->halfmove = 0;
    g->fullmove = 1;

    memset(g->history, 0, sizeof(g->history));
    g->ply = 0;
}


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


void makeMove(Game *g, const Move *m) {
    Undo u;
    saveUndo(g, m, &u);

    g->turn ^= 1ULL;
    g->enPassantSq = NO_SQUARE;

    removePiece(&g->board, m->from);

    if (!isNoPiece(m->captured)) {
        handleCapture(g, m);
    }
    
    if (m->flags & FLAG_PROMOTION) {
        setPiece(&g->board, m->to, m->promotion);
    } else {
        setPiece(&g->board, m->to, m->piece);
    }

    if (m->flags & FLAG_CASTLE) {
        handleCastling(g, m);
    }

    if (m->flags & FLAG_DOUBLE_PAWN) {
        g->enPassantSq = (m->from + m->to) / 2;
    }

    updateClocks(g, m);
    updateCastlingRights(g, m);

    if (g->ply < MAX_PLY) {
        g->history[g->ply++] = u;
    }
}


static void saveUndo(const Game *g, const Move *m, Undo *u) {
    u->move = *m;
    u->castling = g->castling;
    u->enPassant = g->enPassantSq;
    u->halfmove = g->halfmove;
    u->fullmove = g->fullmove;
}


static void handleCapture(Game *g, const Move *m) {
    if (m->flags & FLAG_ENPASSANT) {
        removePiece(&g->board, (m->piece.color == WHITE) ? (m->to - 8) : (m->to + 8));
    } else {
        removePiece(&g->board, m->to);
    }
}


static void handleCastling(Game *g, const Move *m) {
    switch (m->to) {
        case g1: {
            removePiece(&g->board, h1);
            setPiece(&g->board, f1, (Piece){WHITE, ROOK});
            break;
        }
        case c1: {
            removePiece(&g->board, a1);
            setPiece(&g->board, d1, (Piece){WHITE, ROOK});
            break;
        }
        case g8: {
            removePiece(&g->board, h8);
            setPiece(&g->board, f8, (Piece){BLACK, ROOK});
            break;
        }
        case c8: {
            removePiece(&g->board, a8);
            setPiece(&g->board, d8, (Piece){BLACK, ROOK});
            break;
        }
        default: {
            break;
        }
    }
}


static void updateClocks(Game *g, const Move *m) {
    if (m->piece.type == PAWN || !isNoPiece(m->captured)) {
        g->halfmove = 0;
    } else {
        g->halfmove++;
    }

    if (g->turn == BLACK) {
        g->fullmove++;
    }
}


static void updateCastlingRights(Game *g, const Move *m) {
    if (m->piece.type == KING) {
        if (m->piece.color == WHITE) {
            g->castling &= ~(CASTLE_WK | CASTLE_WQ);
        }

        if (m->piece.color == BLACK) {
            g->castling &= ~(CASTLE_BK | CASTLE_BQ);
        }
    }
    else if (m->piece.type == ROOK || m->captured.type == ROOK){
        if (m->from == h1 || m->to == h1) {
            g->castling &= ~(CASTLE_WK);
        }

        if (m->from == a1 || m->to == a1) {
            g->castling &= ~(CASTLE_WQ);
        }

        if (m->from == h8 || m->to == h8) {
            g->castling &= ~(CASTLE_BK);
        }

        if (m->from == a8 || m->to == a8) {
            g->castling &= ~(CASTLE_BQ);
        }
    }
}


void unmakeMove(Game *g) {
    if (g->ply <= 0) {
        return;
    }

    const Undo *prev = &g->history[--g->ply];

    g->turn = flipColor(g->turn);

    if (prev->move.flags & FLAG_CASTLE) {
        revertCastling(g, prev);
    } else {
        removePiece(&g->board, prev->move.to);
        setPiece(&g->board, prev->move.from, prev->move.piece);
    }

    if (!isNoPiece(prev->move.captured)) {
        revertCapture(g, prev);
    }

    revertState(g, prev);
}


static void revertCastling(Game *g, const Undo *prev) {
    switch (prev->move.to) {
        case g1: {
            removePiece(&g->board, g1);
            setPiece(&g->board, e1, (Piece){WHITE, KING});

            removePiece(&g->board, f1);
            setPiece(&g->board, h1, (Piece){WHITE, ROOK});
            break;
        }
        case c1: {
            removePiece(&g->board, c1);
            setPiece(&g->board, e1, (Piece){WHITE, KING});

            removePiece(&g->board, d1);
            setPiece(&g->board, a1, (Piece){WHITE, ROOK});
            break;
        }
        case g8: {
            removePiece(&g->board, g8);
            setPiece(&g->board, e8, (Piece){BLACK, KING});

            removePiece(&g->board, f8);
            setPiece(&g->board, h8, (Piece){BLACK, ROOK});
            break;
        }
        case c8: {
            removePiece(&g->board, c8);
            setPiece(&g->board, e8, (Piece){BLACK, KING});

            removePiece(&g->board, d8);
            setPiece(&g->board, a8, (Piece){BLACK, ROOK});
            break;
        }
        default: {
            break;
        }
    }
}


static void revertCapture(Game *g, const Undo *prev) {
    if (prev->move.flags & FLAG_ENPASSANT) {
        Square sq = (prev->move.piece.color == WHITE) ? (prev->move.to - 8) : (prev->move.to + 8);

        setPiece(&g->board, sq, prev->move.captured);
    } else {
        setPiece(&g->board, prev->move.to, prev->move.captured);
    }
}


static void revertState(Game *g, const Undo *prev) {
    g->castling = prev->castling;
    g->enPassantSq = prev->enPassant;
    g->halfmove = prev->halfmove;
    g->fullmove = prev->fullmove;
}


PositionStatus getPositionStatus(Game *g) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);
    bool check = inCheck(g, g->turn);

    if (moveCount == 0) {
        return (check) ? POSITION_CHECKMATE : POSITION_STALEMATE;
    }

    return (check) ? POSITION_CHECK : POSITION_NORMAL;
}