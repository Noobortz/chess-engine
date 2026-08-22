#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "position/game.h"
#include "util/bit_funcs.h"
#include "position/board.h"
#include "io/fen.h"
#include "movegen/attack.h"
#include "movegen/move_gen.h"
#include "position/zobrist.h"
#include "position/draw.h"

// makeMove() helpers
static void saveUndo(const Game *g, Move m, Undo *u);
static void toggleSide(Game *g);

static void handleCapture(Game *g, Move m);
static void handleCastling(Game *g, Move m);

static void updateCastleRights(Game *g, Move m);
static void updateEnPassant(Game *g, Move m);
static void updateClocks(Game *g, Move m);

static void setPieceWithHash(Game *g, Square sq, Piece p);
static void removePieceWithHash(Game *g, Square sq);

// unmakeMove() helpers
static void revertCastling(Game *g, const Undo *prev);
static void revertCapture(Game *g, const Undo *prev);
static void revertState(Game *g, const Undo *prev);

void clearGame(Game *g) {
    clearBoard(&g->board);

    g->sideToMove = WHITE;
    g->castleRights = CASTLE_NONE;
    g->enPassantSq = NO_SQUARE;
    g->halfmoveClock = 0;
    g->fullmoveNumber = 1;

    memset(g->history, 0, sizeof(g->history));
    g->ply = 0;

    g->positionHash = 0ULL;
}


void initGame(Game *g) {
    clearGame(g);

    initBoard(&g->board);

    g->sideToMove = WHITE;
    g->castleRights = CASTLE_WK | CASTLE_WQ | CASTLE_BK | CASTLE_BQ;
    g->enPassantSq = NO_SQUARE;
    g->halfmoveClock = 0;
    g->fullmoveNumber = 1;

    memset(g->history, 0, sizeof(g->history));
    g->ply = 0;

    g->positionHash = generateHash(g);
}

// makeMove()---------------------------------------

void makeMove(Game *g, Move m) {
    Undo u;
    saveUndo(g, m, &u);

    //--------------------------------------------------

    toggleSide(g);
    removePieceWithHash(g, m.from);

    //--------------------------------------------------

    if (m.flags & FLAG_CAPTURE) {
        handleCapture(g, m);
    }

    //--------------------------------------------------
    
    if (m.flags & FLAG_PROMOTION) {
        setPieceWithHash(g, m.to, m.promotion);
    } else {
        setPieceWithHash(g, m.to, m.piece);
    }

    //--------------------------------------------------

    if (m.flags & FLAG_CASTLE) {
        handleCastling(g, m);
    }

    //--------------------------------------------------

    updateEnPassant(g, m);
    updateCastleRights(g, m);
    updateClocks(g, m);

    if (g->ply < MAX_PLY) {
        g->history[g->ply++] = u;
    }
}


static void saveUndo(const Game *g, Move m, Undo *u) {
    u->move           = m;
    u->castleRights   = g->castleRights;
    u->enPassantSq    = g->enPassantSq;
    u->halfmoveClock  = g->halfmoveClock;
    u->fullmoveNumber = g->fullmoveNumber;
    u->positionHash   = g->positionHash;
}


static void toggleSide(Game *g) {
    g->sideToMove ^= 1ULL;
    g->positionHash ^= sideKey;
}


static void handleCapture(Game *g, Move m) {
    if (m.flags & FLAG_EN_PASSANT) {
        removePieceWithHash(g, (m.piece.color == WHITE) ? (m.to - 8) : (m.to + 8));
    } else {
        removePieceWithHash(g, m.to);
    }
}


static void handleCastling(Game *g, Move m) {
    switch (m.to) {
        case g1: {
            removePieceWithHash(g, h1);
            setPieceWithHash(g, f1, (Piece){WHITE, ROOK});
            break;
        }

        case c1: {
            removePieceWithHash(g, a1);
            setPieceWithHash(g, d1, (Piece){WHITE, ROOK});
            break;
        }

        case g8: {
            removePieceWithHash(g, h8);
            setPieceWithHash(g, f8, (Piece){BLACK, ROOK});
            break;
        }

        case c8: {
            removePieceWithHash(g, a8);
            setPieceWithHash(g, d8, (Piece){BLACK, ROOK});
            break;
        }

        default: {
            break;
        }
    }
}


static void updateCastleRights(Game *g, Move m) {
    g->positionHash ^= castleKeys[g->castleRights];

    if (m.piece.type == KING) {
        if (m.piece.color == WHITE) {
            g->castleRights &= ~(CASTLE_WK | CASTLE_WQ);
        }

        if (m.piece.color == BLACK) {
            g->castleRights &= ~(CASTLE_BK | CASTLE_BQ);
        }
    }
    else if (m.piece.type == ROOK || m.captured.type == ROOK){
        if (m.from == h1 || m.to == h1) {
            g->castleRights &= ~(CASTLE_WK);
        }

        if (m.from == a1 || m.to == a1) {
            g->castleRights &= ~(CASTLE_WQ);
        }

        if (m.from == h8 || m.to == h8) {
            g->castleRights &= ~(CASTLE_BK);
        }

        if (m.from == a8 || m.to == a8) {
            g->castleRights &= ~(CASTLE_BQ);
        }
    }

    g->positionHash ^= castleKeys[g->castleRights];
}


static void updateEnPassant(Game *g, Move m) {
    if (g->enPassantSq != NO_SQUARE) {
        g->positionHash ^= epKeys[fileOf(g->enPassantSq)];;
    }

    g->enPassantSq = NO_SQUARE;

    if (m.flags & FLAG_DOUBLE_PUSH) {
        Square enPassantSq = (m.from + m.to) / 2;

        g->enPassantSq = enPassantSq;
        g->positionHash ^= epKeys[fileOf(enPassantSq)];
    }
}


static void updateClocks(Game *g, Move m) {
    if (m.piece.type == PAWN || m.flags & FLAG_CAPTURE) {
        g->halfmoveClock = 0;
    } else {
        g->halfmoveClock++;
    }

    if (g->sideToMove == BLACK) {
        g->fullmoveNumber++;
    }
}


static void setPieceWithHash(Game *g, Square sq, Piece p) {
    if (isSamePiece(p, NO_PIECE)) {
        return;
    }

    setPiece(&g->board, sq, p);
    g->positionHash ^= pieceKeys[p.color][p.type][sq];
}


static void removePieceWithHash(Game *g, Square sq) {
    Piece p = getPiece(&g->board, sq);

    if (isSamePiece(p, NO_PIECE)) {
        return;
    }

    removePiece(&g->board, sq);
    g->positionHash ^= pieceKeys[p.color][p.type][sq];
}

// unmakeMove()-------------------------------------

void unmakeMove(Game *g) {
    if (g->ply <= 0) {
        return;
    }

    const Undo *prev = &g->history[--g->ply];

    g->sideToMove = flipColor(g->sideToMove);

    //--------------------------------------------------

    if (prev->move.flags & FLAG_CASTLE) {
        revertCastling(g, prev);
    } else {
        removePiece(&g->board, prev->move.to);
        setPiece(&g->board, prev->move.from, prev->move.piece);
    }

    //--------------------------------------------------

    if (prev->move.flags & FLAG_CAPTURE) {
        revertCapture(g, prev);
    }

    //--------------------------------------------------

    revertState(g, prev);
    g->positionHash = prev->positionHash;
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
    if (prev->move.flags & FLAG_EN_PASSANT) {
        Square sq = (prev->move.piece.color == WHITE) ? (prev->move.to - 8) : (prev->move.to + 8);

        setPiece(&g->board, sq, prev->move.captured);
    } else {
        setPiece(&g->board, prev->move.to, prev->move.captured);
    }
}


static void revertState(Game *g, const Undo *prev) {
    g->castleRights   = prev->castleRights;
    g->enPassantSq    = prev->enPassantSq;
    g->halfmoveClock  = prev->halfmoveClock;
    g->fullmoveNumber = prev->fullmoveNumber;
}


PositionStatus getPositionStatus(Game *g) {
    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);
    bool check = inCheck(g, g->sideToMove);

    if (check) {
        return (moveCount == 0) ? POSITION_CHECKMATE : POSITION_CHECK;
    }

    if (moveCount == 0) {
        return POSITION_STALEMATE;
    }

    return (isInsufficientMaterial(g) ||
            isFiftyMoveRule(g) ||
            isSeventyFiveMoveRule(g) ||
            isThreefoldRepetition(g) ||
            isFivefoldRepetition(g)
        ) ? POSITION_DRAW : POSITION_NORMAL;
}