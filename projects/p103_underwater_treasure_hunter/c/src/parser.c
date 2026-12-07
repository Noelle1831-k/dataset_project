#include "app.h"

#include <ctype.h>

int split_line(char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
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
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < MAX_TOKEN_LEN - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *token, long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long magnitude = 0;
    const long limit = 1000000000L;
    while (token[index] != '\0') {
        unsigned char ch = (unsigned char)token[index];
        if (!isdigit(ch)) {
            return false;
        }
        magnitude = magnitude * 10 + (long)(ch - '0');
        if (magnitude > limit) {
            return false;
        }
        index += 1;
    }
    *value = sign < 0 ? -magnitude : magnitude;
    return true;
}

bool parse_positive(const char *token, int limit, int *value) {
    long parsed = 0;
    if (!parse_int(token, &parsed)) {
        return false;
    }
    if (parsed <= 0 || parsed > (long)limit) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_count(char tokens[][MAX_TOKEN_LEN], int count, int index,
                 int default_value, int limit, int *value) {
    if (index >= count) {
        *value = default_value;
        return true;
    }
    long parsed = 0;
    if (!parse_int(tokens[index], &parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > (long)limit) {
        return false;
    }
    *value = (int)parsed;
    return true;
}
