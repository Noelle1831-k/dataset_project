#include "app.h"
#include <ctype.h>

int split_args(char *line, char *args[], int max_args) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_args) {
        args[count] = token;
        count++;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_int(const char *text, int *value) {
    char *end = NULL;
    long parsed;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    parsed = strtol(text, &end, 10);
    if (end == text || *end != '\0') {
        return 0;
    }
    if (parsed < -1000000000L || parsed > 1000000000L) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_term(const char *text) {
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length > 32) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int require_argc(int argc, int expected) {
    return argc == expected;
}
