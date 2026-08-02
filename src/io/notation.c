#include <stdio.h>
#include <string.h>
#include "io/notation.h"
#include "board/piece.h"
#include "movegen/attack.h"
#include "movegen/move_gen.h"

const char pieceToASCIITable[2][6] = {
    {'P', 'N', 'B', 'R', 'Q', 'K'}, 
    {'p', 'n', 'b', 'r', 'q', 'k'}
};

static const char pieceToSAN[] = {
    'P', 'N', 'B', 'R', 'Q', 'K'
};

const Piece ASCIIToPiece[256] = {
    ['P'] = {PAWN,   WHITE}, ['p'] = {PAWN,   BLACK},
    ['N'] = {KNIGHT, WHITE}, ['n'] = {KNIGHT, BLACK},
    ['B'] = {BISHOP, WHITE}, ['b'] = {BISHOP, BLACK},
    ['R'] = {ROOK,   WHITE}, ['r'] = {ROOK,   BLACK},
    ['Q'] = {QUEEN,  WHITE}, ['q'] = {QUEEN,  BLACK},
    ['K'] = {KING,   WHITE}, ['k'] = {KING,   BLACK},
    
    ['.'] = {NO_TYPE, NO_COLOR}, 
};

const char* squareToASCII[65] = {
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

void moveToSAN(Game *g, Move move, char *SAN) {
    int pos = 0;

    const char *from = squareToASCII[move.from];
    const char *to   = squareToASCII[move.to];

    // Castling
    if (move.flags & FLAG_CASTLE) {
        if (move.to == g1 || move.to == g8) {
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
        } else if (move.to == c1 || move.to == c8) {
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
            SAN[pos++] = '-';
            SAN[pos++] = 'O';
        }
    } else {
        if (move.piece.type != PAWN) {
            // Piece letter-------------------------------------

            SAN[pos++] = pieceToSAN[move.piece.type];

            // Disambiguation-----------------------------------

            Move moveList[MAX_MOVE_COUNT];
            int moveCount = generateMoves(g, moveList);

            int conflicts = 0;
            bool fileUnique = true;
            bool rankUnique = true;

            for (int i = 0; i < moveCount; i++) {
                Move *m = &moveList[i];

                //--------------------------------------------------

                if (m->piece.type != move.piece.type) {
                    continue;
                }

                if (m->to != move.to) {
                    continue;
                }

                if (m->from == move.from) {
                    continue;
                }

                //--------------------------------------------------

                conflicts++;

                bool sameFile = fileOf(m->from) == fileOf(move.from);
                bool sameRank = rankOf(m->from) == rankOf(move.from);

                if (sameFile) {
                    fileUnique = false;
                } 
                
                if (sameRank) {
                    rankUnique = false;
                }
            }

            //--------------------------------------------------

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

        // Capture------------------------------------------

        if (!isNoPiece(move.captured)) {
            if (move.piece.type == PAWN) {
                SAN[pos++] = from[0];
            }
                
            SAN[pos++] = 'x';
        }

        // Destination--------------------------------------

        SAN[pos++] = to[0];
        SAN[pos++] = to[1];

        // Promotion----------------------------------------
        
        if (move.flags & FLAG_PROMOTION) {
            SAN[pos++] = '=';
            SAN[pos++] = pieceToSAN[move.promotion.type];
        }
    }

    makeMove(g, &move);

    // Check/Checkmate--------------------------------

    PositionStatus status = getPositionStatus(g);
    switch (status) {
        case POSITION_CHECK: 
            SAN[pos++] = '+';
            break;

        case POSITION_CHECKMATE: 
            SAN[pos++] = '#';
            break;

        default: 
            break;
    }

    unmakeMove(g);

    SAN[pos] = '\0';
}