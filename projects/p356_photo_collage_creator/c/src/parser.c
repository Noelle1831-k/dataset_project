#include "app.h"

#define INT_LIMIT 1000000000LL

int parse_integer(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
        if (token[0] == '-') {
            sign = -1;
        }
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long magnitude = 0;
    size_t index = start;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        magnitude = magnitude * 10 + (long long)(ch - '0');
        if (magnitude > INT_LIMIT) {
            return 0;
        }
        index += 1;
    }
    *value = sign * magnitude;
    return 1;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' ||
               *cursor == '\r' || *cursor == '\n') {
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
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int read_values(char **tokens, int token_count, int first, int count,
                long long *values) {
    if (token_count != first + count) {
        return 0;
    }
    int offset = 0;
    while (offset < count) {
        long long value = 0;
        if (!parse_integer(tokens[first + offset], &value)) {
            return 0;
        }
        values[offset] = value;
        offset += 1;
    }
    return 1;
}
