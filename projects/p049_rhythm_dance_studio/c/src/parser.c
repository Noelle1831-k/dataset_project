#include "app.h"
#include <ctype.h>

int split_line(char *line, char tokens[][TOKEN_LEN], int max_tokens) {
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
            if (length < TOKEN_LEN - 1) {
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

int parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
        if (token[index] == '\0') {
            return 0;
        }
    }
    long long value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

bool valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 15) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_text(const char *token, size_t limit) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (isspace((unsigned char)token[index])) {
            return false;
        }
    }
    return true;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
