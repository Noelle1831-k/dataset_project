#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_BUF], int max) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int len = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (len < TOKEN_BUF - 1) {
                tokens[count][len] = line[index];
                len += 1;
            }
            index += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
        if (count >= max) {
            break;
        }
    }
    return count;
}

int ci_equal(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        char a = (char)toupper((unsigned char)left[index]);
        char b = (char)toupper((unsigned char)right[index]);
        if (a != b) {
            return 0;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

int parse_integer(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    const char *cursor = token;
    int negative = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = (*cursor == '-');
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long accum = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        accum = accum * 10 + (*cursor - '0');
        if (accum > 1000000000LL) {
            return 0;
        }
        cursor += 1;
    }
    if (negative) {
        accum = -accum;
    }
    *out = (int)accum;
    return 1;
}

int parse_value(const char *token, int *out) {
    int value = 0;
    if (!parse_integer(token, &value)) {
        return 0;
    }
    if (value < VALUE_MIN || value > VALUE_MAX) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parse_integer(token, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_id(const char *token, char *out) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length < 1 || length > ID_MAX_LEN) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        if (isalnum((unsigned char)ch) || ch == '_' || ch == '-') {
            index += 1;
            continue;
        }
        return 0;
    }
    memcpy(out, token, length);
    out[length] = '\0';
    return 1;
}
