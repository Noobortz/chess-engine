#include <stdio.h>
#include <string.h>
#include "notation.h"
#include "piece.h"
#include "attack.h"
#include "move_gen.h"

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

            // Piece letter
            SAN[pos++] = pieceToSAN[move.piece.type];

            //--------------------------------------------------

            // Disambiguation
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

        //--------------------------------------------------

        // Capture
        if (!isNoPiece(move.captured)) {
            if (move.piece.type == PAWN) {
                SAN[pos++] = from[0];
            }
                
            SAN[pos++] = 'x';
        }

        //--------------------------------------------------

        // Destination
        SAN[pos++] = to[0];
        SAN[pos++] = to[1];

        //--------------------------------------------------

        // Promotion
        if (move.flags & FLAG_PROMOTION) {
            SAN[pos++] = '=';
            SAN[pos++] = pieceToSAN[move.promotion.type];
        }
    }

    makeMove(g, &move);

    // Check/Checkmate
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


/*
moveToSAN() Precedence

1. Castling
   - O-O
   - O-O-O
   - Skip steps 2–6 if castling

2. Piece letter
   - Pawn -> blank
   - Knight -> N
   - Bishop -> B
   - Rook -> R
   - Queen -> Q
   - King -> K

3. Disambiguation (non-pawns only)
   - File
   - Rank
   - File + Rank

4. Capture
   - Piece: x
   - Pawn: <source file>x

5. Destination square
   - e4
   - f6
   - h8
   - etc.

6. Promotion
   - =Q
   - =R
   - =B
   - =N

7. Make the move

8. Check / Checkmate
   - + (check)
   - # (checkmate)

9. Unmake the move

10. Return SAN

Example:
e4
Nf3
Bxe6
exd5
Nbd2
R1e3
Qc3e3
Nbxd7
R1xe5
Qc3xe3
e8=Q
axb8=N
O-O
O-O-O
Qh7+
Qh8#
axb8=Q+
O-O#
*/