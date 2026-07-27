#include <stdio.h>
#include <string.h>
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
    FILE *fp = fopen(PROJECT_ROOT "/positions/perfect_perft.txt", "r");

    if (fp == NULL) {
        return;
    }

    //--------------------------------------------------

    Game g;
    char content[MAX_FEN_LENGTH];
    PerftTest currTest = (PerftTest){"", 0, 0};

    while (fgets(content, sizeof(content), fp) != NULL) {
        cleanString(content);
        strcpy(currTest.position, content); // read position

        if (fgets(content, sizeof(content), fp) == NULL) {break;}
        cleanString(content);
        currTest.depth = (int)strtol(content, NULL, 10); // read depth

        if (fgets(content, sizeof(content), fp) == NULL) {break;}
        cleanString(content);
        currTest.expected = strtoull(content, NULL, 10); // read expected

        fgets(content, sizeof(content), fp); // consume blank line

        //--------------------------------------------------

        clearGame(&g);
        loadFEN(&g, currTest.position);

        uint64_t result = perft(&g, currTest.depth);
        uint64_t expected = currTest.expected;

        if (result == expected) {
            printf("\x1B[32m" " HIT" "\x1B[0m");
        } else {
            printf("\x1B[31m" "MISS" "\x1B[0m");
        }
        printf(" - ");
        printf("Expected: %-10llu ", expected);
        printf("Result: %llu\n", result);
    }

    //--------------------------------------------------

    fclose(fp);
}