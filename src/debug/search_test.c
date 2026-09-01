#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "search/search.h"
#include "debug/search_test.h"
#include "position/game.h"
#include "search/tt.h"

// -----------------------------------------------

static bool readSearchTest(FILE *fp, SearchTest *test);
static void parseBestMoves(char *content, SearchTest *test);
static void parsePositionID(char *content, SearchTest *test);

// -----------------------------------------------

void searchTest(int depth) {
    FILE *fp = fopen(PROJECT_ROOT "/" POSITIONS_FOLDER "/bratko_kopec.epd", "r");

    if (fp == NULL) {
        return;
    }

    Game g;
    SearchTest currTest;

    int successCount = 0;
    int totalTest = 0;

    uint64_t totalTime = 0;

    while (readSearchTest(fp, &currTest)) {
        clearGame(&g);
        ttClear();

        loadFEN(&g, currTest.position);

        totalTest++;

        SearchContext search = {0};
        search.timeLimit = SEARCH_TEST_TIME_LIMIT;

        BestMove best = searchBestMove(&g, depth, &search);

        totalTime += search.elapsedTime;

        char bmSAN[MAX_SAN_LENGTH];
        moveToSAN(&g, best.move, bmSAN);

        // --------------------------------------------------

        bool match = false;
        for (int i = 0; i < currTest.bestMoveCount; i++) {
            if (!strcmp(bmSAN, currTest.bestMoves[i])) {
                match = true;
            }
        }

        // --------------------------------------------------

        if (match) {
            printf(" %s", "[" "\x1B[32m" "HIT" "\x1B[0m" "]");
            successCount++;
        } else {
            printf("%s", "[" "\x1B[31m" "MISS" "\x1B[0m" "]");
        }

        printf("  ");

        // --------------------------------------------------

        printf("%-5s", currTest.id);
        printf("  ");

        // --------------------------------------------------

        printf("Result: %-5s", bmSAN);
        printf("  ");

        // --------------------------------------------------

        printf("Expected: ");
        for (int i = 0; i < currTest.bestMoveCount; i++) {
            printf("%-5s ", currTest.bestMoves[i]);
        }
        putchar('\n');

        // --------------------------------------------------

        printf("               "); // strlen("[xxxx]__BK.id__")
        printf("Nodes: %lld\n", search.nodes);
        
        printf("               ");
        printf("Elapsed time: %lld ms\n", search.elapsedTime);

        // --------------------------------------------------

        putchar('\n');
    }

    printf("Final Result: %s  ", (successCount == totalTest) ? "\x1B[32m" " SUCCESS" "\x1B[0m" : "\x1B[31m" " FAILURE" "\x1B[0m");
    printf("(%d/%d)  ", successCount, totalTest);
    printf("(Total elapsed time: %lld ms)", totalTime);
    putchar('\n');
    putchar('\n');

    // --------------------------------------------------

    fclose(fp);
}


static bool readSearchTest(FILE *fp, SearchTest *test) {
    char content[MAX_STR_LENGTH];

    if (!fgets(content, sizeof(content), fp)) {
        return false;
    }

    char *pBM = strstr(content, "bm");

    if (!pBM) {
        return false;
    }

    // --------------------------------------------------

    parseBestMoves(content, test);

    // --------------------------------------------------

    parsePositionID(content, test);

    // --------------------------------------------------

    *(pBM - 1) = '\0';
    snprintf(test->position, MAX_FEN_LENGTH, "%s 0 1", content);

    return true;
}


static void parseBestMoves(char *content, SearchTest *test) {
    char keyword[] = "bm";
    char *pBM = strstr(content, keyword);

    if (!pBM) {
        test->bestMoveCount = 0;
        return;
    }

    int bmCount = 0;
    char *p = pBM + strlen(keyword) + 1;

    while (*p && *p != ';' && bmCount < MAX_MOVE_COUNT) {
        char *start = p;

        while (*p && *p != ' ' && *p != ';') {
            p++;
        }

        size_t length = (size_t)(p - start);

        memcpy(test->bestMoves[bmCount], start, length);
        test->bestMoves[bmCount][length] = '\0';

        bmCount++;

        if (*p == ' ') {
            p++;
        }
    }

    test->bestMoveCount = bmCount;
}


static void parsePositionID(char *content, SearchTest *test) {
    char *keyword = "id";
    char *pID = strstr(content, keyword);

    if (!pID) {
        return;
    }

    char *p = pID + strlen(keyword) + 2;
    char *start = p;

    while (*p && *p != '"' && *p != ';') {
        p++;
    }

    size_t len = (size_t)(p - start);

    memcpy(test->id, start, len);
    test->id[len] = '\0';
}


void printSearch(Game *g, int depth) {
    SearchContext search = {0};
    search.timeLimit = SEARCH_TEST_TIME_LIMIT;

    BestMove best = searchBestMove(g, depth, &search);

    printf("Depth: %d\n", depth);

    if (isSameMove(best.move, NO_MOVE)) {
        printf("No legal move.\n");
    } else {
        printf("Best move: ");
        printMove(best.move);

        printf("Score: %d\n", best.score);
        
        printf("Nodes: %lld\n", search.nodes);
        printf("Elapsed time: %lld ms\n", search.elapsedTime);
        printf("NPS: %.2f N/ms\n", (double)(search.nodes / search.elapsedTime));
    }
}