#include "app.h"

#include <ctype.h>

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int count_args(int count, int expected) {
    return count == expected;
}

int parse_integer(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t length = strlen(token);
    if (length > 12) {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    long long parsed = 0;
    size_t index = start;
    while (index < length) {
        if (!isdigit((unsigned char)token[index])) {
            return 0;
        }
        parsed = parsed * 10 + (token[index] - '0');
        index++;
    }
    if (token[0] == '-') {
        parsed = -parsed;
    }
    if (parsed < -COORD_LIMIT || parsed > COORD_LIMIT) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

bool valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > ID_MAX) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char character = token[index];
        bool lower = character >= 'a' && character <= 'z';
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!lower && !upper && !digit && character != '_' && character != '-') {
            return false;
        }
        index++;
    }
    return true;
}
