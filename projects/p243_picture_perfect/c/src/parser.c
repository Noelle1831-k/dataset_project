#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

static bool is_alpha_num(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

bool split_line(const char *line, char tokens[][MAX_TOKEN_LEN], int *count) {
    int used = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && is_space(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && !is_space(line[index])) {
            index += 1;
        }
        size_t span = index - start;
        if (used >= MAX_TOKENS) {
            *count = used;
            return false;
        }
        if (span >= MAX_TOKEN_LEN) {
            span = MAX_TOKEN_LEN - 1;
        }
        memcpy(tokens[used], line + start, span);
        tokens[used][span] = '\0';
        used += 1;
    }
    *count = used;
    return true;
}

bool is_ident(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!is_alpha_num(text[index])) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, long *out) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-' || text[0] == '+') {
        start = 1;
    }
    if (start >= length || length - start > 10) {
        return false;
    }
    for (size_t index = start; index < length; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    long value = 0;
    for (size_t index = start; index < length; index += 1) {
        value = value * 10 + (text[index] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < -1000000000L || value > 1000000000L) {
        return false;
    }
    *out = value;
    return true;
}
