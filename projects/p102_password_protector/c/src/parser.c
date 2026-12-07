#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
        || ch == '\v' || ch == '\f';
}

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int split_fields(const char *line, char tokens[][TOKEN_SIZE], int max_fields) {
    int count = 0;
    int length = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (is_space_char(ch)) {
            if (length > 0) {
                tokens[count][length] = '\0';
                count += 1;
                length = 0;
                if (count >= max_fields) {
                    return count;
                }
            }
        } else if (length < TOKEN_SIZE - 1) {
            tokens[count][length] = ch;
            length += 1;
        }
        cursor += 1;
    }
    if (length > 0 && count < max_fields) {
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool is_token(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > MAX_TOKEN) {
        return false;
    }
    size_t i;
    for (i = 0; i < length; i += 1) {
        unsigned char code = (unsigned char)value[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parse_int_token(const char *token, int low, int high, int *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    long long value = 0;
    size_t i;
    for (i = start; i < length; i += 1) {
        if (!is_digit_char(token[i])) {
            return false;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 2000000) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}
