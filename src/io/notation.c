#include <stdio.h>
#include <string.h>
#include "io/notation.h"
#include "position/piece.h"
#include "movegen/attack.h"
#include "movegen/move_gen.h"
#include "api/engine.h"

// -----------------------------------------------

const char PieceToASCII[2][PIECE_TYPE_COUNT] = {
    [WHITE] = {'P', 'N', 'B', 'R', 'Q', 'K'},
    [BLACK] = {'p', 'n', 'b', 'r', 'q', 'k'}
};

const char PieceToSAN[PIECE_TYPE_COUNT] = {
    [PAWN]   = 'P',
    [KNIGHT] = 'N',
    [BISHOP] = 'B',
    [ROOK]   = 'R',
    [QUEEN]  = 'Q',
    [KING]   = 'K'
};

const Piece ASCIIToPiece[256] = {
    ['P'] = {WHITE, PAWN},   ['p'] = {BLACK, PAWN},
    ['N'] = {WHITE, KNIGHT}, ['n'] = {BLACK, KNIGHT},
    ['B'] = {WHITE, BISHOP}, ['b'] = {BLACK, BISHOP},
    ['R'] = {WHITE, ROOK},   ['r'] = {BLACK, ROOK},
    ['Q'] = {WHITE, QUEEN},  ['q'] = {BLACK, QUEEN},
    ['K'] = {WHITE, KING},   ['k'] = {BLACK, KING},
    
    ['.'] = {NO_COLOR, NO_TYPE}, 
};

const char* SquareToASCII[65] = {
    "a1", "b1", "c1", "d1", "e1", "f1", "g1", "h1", 
    "a2", "b2", "c2", "d2", "e2", "f2", "g2", "h2", 
    "a3", "b3", "c3", "d3", "e3", "f3", "g3", "h3", 
    "a4", "b4", "c4", "d4", "e4", "f4", "g4", "h4", 
    "a5", "b5", "c5", "d5", "e5", "f5", "g5", "h5", 
    "a6", "b6", "c6", "d6", "e6", "f6", "g6", "h6", 
    "a7", "b7", "c7", "d7", "e7", "f7", "g7", "h7", 
    "a8", "b8", "c8", "d8", "e8", "f8", "g8", "h8", 
    "-"
};

// -----------------------------------------------

void moveToSAN(Game *g, Move m, char *SAN) {
    int pos = 0;

    const char *from = SquareToASCII[m.from];
    const char *to   = SquareToASCII[m.to];

    // Castling ---------------------------------------
    if (m.flags & FLAG_CASTLE) {
        if (m.to == g1 || m.to == g8) {
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
        } else if (m.to == c1 || m.to == c8) {
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
        }
    } else {
        if (m.piece.type != PAWN) {
            // Piece letter ----------------------------------
            SAN[pos++] = PieceToSAN[m.piece.type];

            // Disambiguation --------------------------------
            Move moveList[MAX_MOVE_COUNT];
            int moveCount = generateMoves(g, moveList);

            int conflicts = 0;
            bool fileUnique = true;
            bool rankUnique = true;

            for (int i = 0; i < moveCount; i++) {
                Move *currMove = &moveList[i];

                // -----------------------------------------------

                if (currMove->piece.type != m.piece.type) {
                    continue;
                }

                if (currMove->to != m.to) {
                    continue;
                }

                if (currMove->from == m.from) {
                    continue;
                }

                // -----------------------------------------------

                conflicts++;

                bool sameFile = fileOf(currMove->from) == fileOf(m.from);
                bool sameRank = rankOf(currMove->from) == rankOf(m.from);

                if (sameFile) {
                    fileUnique = false;
                } 
                
                if (sameRank) {
                    rankUnique = false;
                }
            }

            // -----------------------------------------------

            if (conflicts > 0) {
                if (fileUnique) {
                    SAN[pos++] = from[0];
                } else if (rankUnique) {
                    SAN[pos++] = from[1];
                } else {
                    SAN[pos++] = from[0];
                    SAN[pos++] = from[1];
                }
            }
        }

        // Capture ---------------------------------------
        if (m.flags & FLAG_CAPTURE) {
            if (m.piece.type == PAWN) {
                SAN[pos++] = from[0];
            }
                
            SAN[pos++] = 'x';
        }

        // Destination -----------------------------------
        SAN[pos++] = to[0];
        SAN[pos++] = to[1];

        // Promotion -------------------------------------
        if (m.flags & FLAG_PROMOTION) {
            SAN[pos++] = '=';
            SAN[pos++] = PieceToSAN[m.promotion.type];
        }
    }

    makeMove(g, m);

    // Check/Checkmate -------------------------------
    PositionStatus status = engineGetPositionStatus(g);
    switch (status) {
        case POSITION_CHECK: {
            SAN[pos++] = '+';
            break;
        }

        case POSITION_CHECKMATE: {
            SAN[pos++] = '#';
            break;
        }

        default: {
            break;
        }
    }

    unmakeMove(g);

    SAN[pos] = '\0';
}