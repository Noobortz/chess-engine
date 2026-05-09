#include <stdio.h>
#include <stdint.h>
#include "perft.h"
#include "game.h"
#include "move_gen.h"
#include "notation.h"
#include "debug.h"

static void sortDivide(DivideEntry entries[], int count);
static inline bool isBefore(Move a, Move b);

uint64_t perft(Game *g, int depth) {
    if (depth == 0) {
        return 1ULL;
    }

    uint64_t nodes = 0;

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    for (int i = 0; i < moveCount; i++) {
        makeMove(g, &moveList[i]);

        nodes += perft(g, depth - 1);

        unmakeMove(g);
    }

    return nodes;
}


uint64_t divide(Game *g, int depth) {
    uint64_t nodes = 0;

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    DivideEntry entries[moveCount];

    for (int i = 0; i < moveCount; i++) {
        Move *m = &moveList[i];

        makeMove(g, m);

        uint64_t currNodes = perft(g, depth - 1);

        unmakeMove(g);

        DivideEntry entry = {*m, currNodes};
        entries[i] = entry;

        nodes += currNodes;
    }

    sortDivide(entries, moveCount);

    for (int i = 0; i < moveCount; i++) {
        printf("%s%s: %llu\n", squareToASCII[entries[i].move.from], squareToASCII[entries[i].move.to], entries[i].nodes);
    }

    printf("Total: %llu", nodes);

    return nodes;
}


static void sortDivide(DivideEntry entries[], int count) {
    for (int i = 1; i < count; i++) {
        DivideEntry key = entries[i];
        int j = i - 1;

        while (j >= 0 && isBefore(key.move, entries[j].move)) {
            entries[j + 1] = entries[j];
            j--;
        }

        entries[j + 1] = key;
    }
}


static inline bool isBefore(Move a, Move b) {
    if (a.from == b.from) {
        return a.to < b.to;
    }
    
    return a.from < b.from;
}


void perfectPerft(void) {
    static const Test tests[] = {
        {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",             6, 119060324}, 
        {"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", 5, 193690690}, 
        {"8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",                            7, 178633661}, 
        {"r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",     5, 15833292},
        {"1k6/1b6/8/8/7R/8/8/4K2R b K - 0 1",                                    5, 1063513}, 
        {"3k4/3p4/8/K1P4r/8/8/8/8 b - - 0 1",                                    6, 1134888}, 
        {"8/8/4k3/8/2p5/8/B2P2K1/8 w - - 0 1",                                   6, 1015133}, 
        {"8/8/1k6/2b5/2pP4/8/5K2/8 b - d3 0 1",                                  6, 1440467}, 
        {"5k2/8/8/8/8/8/8/4K2R w K - 0 1",                                       6, 661072}, 
        {"3k4/8/8/8/8/8/8/R3K3 w Q - 0 1",                                       6, 803711}, 
        {"r3k2r/1b4bq/8/8/8/8/7B/R3K2R w KQkq - 0 1",                            4, 1274206}, 
        {"r3k2r/8/3Q4/8/8/5q2/8/R3K2R b KQkq - 0 1",                             4, 1720476}, 
        {"2K2r2/4P3/8/8/8/8/8/3k4 w - - 0 1",                                    6, 3821001}, 
        {"8/8/1P2K3/8/2n5/1q6/8/5k2 b - - 0 1",                                  5, 1004658}, 
        {"4k3/1P6/8/8/8/8/K7/8 w - - 0 1",                                       6, 217342}, 
        {"8/P1k5/K7/8/8/8/8/8 w - - 0 1",                                        6, 92683}, 
        {"K1k5/8/P7/8/8/8/8/8 w - - 0 1",                                        6, 2217}, 
        {"8/k1P5/8/1K6/8/8/8/8 w - - 0 1",                                       7, 567584},     
        {"8/8/2k5/5q2/5n2/8/5K2/8 b - - 0 1",                                    4, 23527}
    };

    int testCount = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < testCount; i++) {
        Test t = tests[i];

        Game g;

        clearGame(&g);
        loadFEN(&g, t.position);

        uint64_t result = perft(&g, t.depth);
        uint64_t expected = t.result;

        if (result == expected) {
            printf("\x1B[32m" " HIT" "\x1B[0m");
        } else {
            printf("\x1B[31m" "MISS" "\x1B[0m");
        }
        printf(" - ");
        printf("Expected: %-10llu ", expected);
        printf("Result: %llu\n", result);
    }
}