#ifndef BIT_FUNCS_H
#define BIT_FUNCS_H

// -----------------------------------------------

#include "position/types.h"

// -----------------------------------------------

static inline void setBit(Bitboard *bb, Square sq) {
    *bb |= (1ULL << sq);

}

static inline void clearBit(Bitboard *bb, Square sq) {
    *bb &= ~(1ULL << sq);
}


static inline int getBit(Bitboard bb, Square sq) {
    return (bb & (1ULL << sq)) != 0;
}


static inline int popLSB(Bitboard *bb) {
    int bitID = __builtin_ctzll(*bb);
    *bb &= (*bb - 1);

    return bitID;
}


static inline int getLSB(Bitboard bb) {
    return __builtin_ctzll(bb);
}


static inline int countBit(Bitboard bb) {
    int count = 0;

    while (bb) {
        count++;
        bb &= (bb - 1);
    }

    return count;
}

// -----------------------------------------------

#endif