#include "app.h"

#include <ctype.h>

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        int length = 0;
        while (cursor[length] != '\0' && !isspace((unsigned char)cursor[length])) {
            length += 1;
        }
        int copy = length;
        if (copy >= TOKEN_LEN) {
            copy = TOKEN_LEN - 1;
        }
        memcpy(tokens[count], cursor, (size_t)copy);
        tokens[count][copy] = '\0';
        count += 1;
        cursor += length;
    }
    return count;
}

int parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2147483647LL) {
            return 0;
        }
        index += 1;
    }
    *value = (int)(sign * parsed);
    return 1;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    int length = (int)strlen(token);
    if (length < 1 || length > 8) {
        return 0;
    }
    for (int i = 0; i < length; ++i) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit) {
            return 0;
        }
    }
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
