#include "app.h"

int token_ok(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int as_int(const char *text, long long *out) {
    size_t length = strlen(text);
    if (length < 1 || length > 12) {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[0] == '-') {
        negative = 1;
        index = 1;
        if (length == 1) {
            return 0;
        }
    }
    long long value = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int parse_line(const char *line, char tokens[][TOKEN_CAP], int max_tokens) {
    size_t length = strlen(line);
    size_t pos = 0;
    int count = 0;
    while (pos < length) {
        while (pos < length && is_space(line[pos])) {
            pos += 1;
        }
        if (pos >= length) {
            break;
        }
        size_t start = pos;
        while (pos < length && !is_space(line[pos])) {
            pos += 1;
        }
        if (count >= max_tokens) {
            continue;
        }
        size_t size = pos - start;
        if (size >= TOKEN_CAP) {
            size = TOKEN_CAP - 1;
        }
        memcpy(tokens[count], line + start, size);
        tokens[count][size] = '\0';
        count += 1;
    }
    return count;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
