#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
            count += 1;
        }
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

int parse_int(const char *token, long long *out) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    const char *body = token;
    long long sign = 1;
    if (*body == '-') {
        sign = -1;
        body += 1;
    }
    if (*body == '\0') {
        return 0;
    }
    long long value = 0;
    while (*body != '\0') {
        if (*body < '0' || *body > '9') {
            return 0;
        }
        value = value * 10 + (long long)(*body - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
        body += 1;
    }
    *out = value * sign;
    return 1;
}

int parse_uint(const char *token, long long *out) {
    long long value = 0;
    if (!parse_int(token, &value)) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int valid_color(long long value) {
    return in_range(value, 0, 9);
}

int valid_rotation(long long value) {
    if (value == 0) {
        return 1;
    }
    if (value == 90 || value == 180) {
        return 1;
    }
    return value == 270;
}

int valid_dims(long long width, long long height) {
    if (!in_range(width, 1, MAX_SIDE)) {
        return 0;
    }
    if (!in_range(height, 1, MAX_SIDE)) {
        return 0;
    }
    return width * height <= MAX_CELLS;
}

int valid_pattern_dims(long long width, long long height) {
    if (!in_range(width, 1, MAX_PATTERN_SIDE)) {
        return 0;
    }
    return in_range(height, 1, MAX_PATTERN_SIDE);
}

int parse_cells(const char *text, int count, int *out) {
    if (text == NULL || count < 0) {
        return 0;
    }
    int length = 0;
    while (text[length] != '\0') {
        length += 1;
    }
    if (length != count) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        out[i] = (int)(ch - '0');
    }
    return 1;
}
