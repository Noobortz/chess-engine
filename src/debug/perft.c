#include <stdio.h>
#include <string.h>
#include "debug/perft.h"
#include "position/game.h"
#include "movegen/move_gen.h"
#include "io/notation.h"
#include "debug/debug_funcs.h"
#include "util/utils.h"
#include "position/zobrist.h"

// -----------------------------------------------

static void sortDivide(DivideEntry entries[], int count);
static inline bool isBefore(Move a, Move b);

static bool readPerftTest(FILE *fp, PerftTest *test);

// -----------------------------------------------

uint64_t perft(Game *g, int depth) {
    if (depth == 0) {
        return 1ULL;
    }

    uint64_t nodes = 0;

    Move moveList[MAX_MOVE_COUNT];
    int moveCount = generateMoves(g, moveList);

    for (int i = 0; i < moveCount; i++) {
        makeMove(g, moveList[i]);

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
        Move m = moveList[i];

        makeMove(g, m);

        uint64_t currNodes = perft(g, depth - 1);

        unmakeMove(g);

        DivideEntry entry = {
            .move  = m, 
            .nodes = currNodes
        };

        entries[i] = entry;

        nodes += currNodes;
    }

    sortDivide(entries, moveCount);

    for (int i = 0; i < moveCount; i++) {
        printf("%s%s: %llu\n", SquareToASCII[entries[i].move.from], SquareToASCII[entries[i].move.to], entries[i].nodes);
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
    return (a.from == b.from) ? (a.to < b.to) : (a.from < b.from);
}


void perftTest(void) {
    FILE *fp = fopen(PROJECT_ROOT "/" POSITIONS_FOLDER "/perft_test.txt", "r");

    if (fp == NULL) {
        return;
    }

    // --------------------------------------------------

    Game g;
    PerftTest currTest;

    int successCount = 0;
    int total = 0;

    while (readPerftTest(fp, &currTest)) {
        clearGame(&g);
        loadFEN(&g, currTest.position);

        total++;

        uint64_t result = perft(&g, currTest.depth);
        uint64_t expected = currTest.expected;

        // --------------------------------------------------

        if (result == expected) {
            printf(" %s", "[" "\x1B[32m" "HIT" "\x1B[0m" "]");
            successCount++;
        } else {
            printf("%s", "[" "\x1B[31m" "MISS" "\x1B[0m" "]");
        }

        printf("  ");

        // --------------------------------------------------

        printf("%-27s", currTest.name);
        printf("  ");

        // --------------------------------------------------
        
        printf("Result: %-9llu", result);
        printf("  ");
        printf("Expected: %-9llu", expected);

        // --------------------------------------------------

        putchar('\n');
    }

    putchar('\n');
    printf("Final Result: %s  ", (successCount == total) ? "\x1B[32m" " SUCCESS" "\x1B[0m" : "\x1B[31m" " FAILURE" "\x1B[0m");
    printf("(%d/%d)", successCount, total);
    putchar('\n');
    putchar('\n');

    // --------------------------------------------------

    fclose(fp);
}


static bool readPerftTest(FILE *fp, PerftTest *test) {
    char content[MAX_FEN_LENGTH];

    // Read name ---------------------------------------
    if (fgets(content, sizeof(content), fp) == NULL) {return false;}
    cleanString(content);
    strcpy(test->name, content);

    // Read position -----------------------------------
    if (fgets(content, sizeof(content), fp) == NULL) {return false;}
    cleanString(content);
    strcpy(test->position, content);

    // Read depth --------------------------------------
    if (fgets(content, sizeof(content), fp) == NULL) {return false;}
    cleanString(content);
    test->depth = (int)strtol(content, NULL, 10);

    // Read expected -----------------------------------
    if (fgets(content, sizeof(content), fp) == NULL) {return false;}
    cleanString(content);
    test->expected = strtoull(content, NULL, 10);

    // Consume blank line ------------------------------
    fgets(content, sizeof(content), fp);

    return true;
}