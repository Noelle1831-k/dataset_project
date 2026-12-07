#include "app.h"
#include <ctype.h>

int tokenize_line(const char *line, char tokens[][MAX_TOKEN]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            return count;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < MAX_TOKEN - 1) {
                tokens[count][length] = *cursor;
            }
            length += 1;
            cursor += 1;
        }
        if (length > MAX_TOKEN - 1) {
            length = MAX_TOKEN - 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int_token(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int pos = 0;
    int sign = 1;
    if (token[pos] == '+' || token[pos] == '-') {
        if (token[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (token[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (token[pos] != '\0') {
        if (token[pos] < '0' || token[pos] > '9') {
            return 0;
        }
        value = value * 10 + (token[pos] - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        pos += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_text(const char *token, int limit) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if ((int)strlen(token) > limit) {
        return 0;
    }
    for (int i = 0; token[i] != '\0'; i += 1) {
        int code = (int)(unsigned char)token[i];
        if (code < 33 || code > 126) {
            return 0;
        }
    }
    return 1;
}
