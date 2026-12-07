#include "app.h"

#include <ctype.h>

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int valid_id(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (strlen(text) > 63) {
        return 0;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        unsigned char character = (unsigned char)text[index];
        if (isspace(character) || character < 32 || character == 127) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_sign(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        return -1;
    }
    if (text[0] == '+') {
        return 1;
    }
    return 0;
}

int parse_int(const char *text, int *value, int minimum, int maximum) {
    if (text == NULL || text[0] == '\0' || value == NULL) {
        return 0;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    long long magnitude = 0;
    size_t index = start;
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return 0;
        }
        magnitude = magnitude * 10 + (text[index] - '0');
        if (magnitude > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < minimum || magnitude > maximum) {
        return 0;
    }
    *value = (int)magnitude;
    return 1;
}

int parse_status(const char *text) {
    if (strcmp(text, "OPEN") == 0) {
        return 0;
    }
    if (strcmp(text, "TRIAGED") == 0) {
        return 1;
    }
    if (strcmp(text, "MITIGATED") == 0) {
        return 2;
    }
    if (strcmp(text, "CLOSED") == 0) {
        return 3;
    }
    return -1;
}

const char *status_name(int code) {
    if (code == 0) {
        return "OPEN";
    }
    if (code == 1) {
        return "TRIAGED";
    }
    if (code == 2) {
        return "MITIGATED";
    }
    if (code == 3) {
        return "CLOSED";
    }
    return "OPEN";
}

int exact_args(int actual, int expected) {
    return actual == expected;
}
