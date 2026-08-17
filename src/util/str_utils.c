#include <string.h>
#include <ctype.h>
#include "util/str_utils.h"

void cleanString(char *str) {
    if (str == NULL) {
        return;
    }

    str[strcspn(str, "\r\n")] = '\0';

    char *start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }

    int length = (int)strlen(str);
    if (length == 0) {
        return;
    }

    char *end = str + length - 1;
    while (end >= str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}