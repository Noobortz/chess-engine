#include <string.h>
#include <ctype.h>
#include "parser.h"

bool parseMove(const char *input, Square *from, Square *to, PieceType *promoType) {
    // Validate length ---------------------------------
    size_t len = strlen(input);
    if (len != 4 && len != 5) {
        return false;
    }

    // Validate src/dest -------------------------------
    if (
        (input[0] < 'a' || input [0] > 'h') ||
        (input[1] < '1' || input [1] > '8') ||
        (input[2] < 'a' || input [2] > 'h') ||
        (input[3] < '1' || input [3] > '8')
    ) {
        return false;
    }

    // Validate promotion piece ------------------------
    if (len == 5) {
        if (
            input[4] != 'n' &&
            input[4] != 'b' &&
            input[4] != 'r' &&
            input[4] != 'q'
        ) {
            return false;
        }
    }

    // Parse -------------------------------------------
    *from = (Square)(input[0] - 'a' + (input[1] - '0' - 1) * 8);
    *to   = (Square)(input[2] - 'a' + (input[3] - '0' - 1) * 8);
    
    if (len == 5) {
        switch (input[4]) {
            case 'n': 
                *promoType = KNIGHT;
                break;

            case 'b':
                *promoType = BISHOP;
                break;

            case 'r':
                *promoType = ROOK;
                break;

            case 'q':
                *promoType = QUEEN;
                break;
        }
    } else {
        *promoType = NO_TYPE;
    }

    return true;
}


bool findMove(const Move moveList[], int moveCount, Square from, Square to, PieceType promoType, Move *m) {
    for (int i = 0; i < moveCount; i++) {
        Move move = moveList[i];

        if (from == move.from &&
            to == move.to &&
            promoType == move.promotion.type
        ) {
            *m = move;

            return true;
        }
    }

    return false;
}