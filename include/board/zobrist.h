#ifndef ZOBRIST_H
#define ZOBRIST_H

#define CASTLE_RIGHTS_NB 16
#define FILE_NB 8

extern uint64_t pieceKeys[2][6][64]; // [PieceColor][PieceType][Square]
extern uint64_t sideKey;
extern uint64_t castleKeys[16]; // [CastleRights]
extern uint64_t epKeys[8]; // [file]

void initZobrist(void);

#endif