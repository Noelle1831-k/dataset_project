#include "app.h"

static bool space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return true;
    }
    if (ch == '\n' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int tokenize_line(const char *line, char tokens[TOK_COUNT][TOK_MAX]) {
    int count = 0;
    size_t idx = 0;
    size_t len = strlen(line);
    while (idx < len) {
        while (idx < len && space_char(line[idx])) {
            idx += 1;
        }
        if (idx >= len) {
            break;
        }
        size_t start = idx;
        while (idx < len && !space_char(line[idx])) {
            idx += 1;
        }
        if (count >= TOK_COUNT) {
            break;
        }
        size_t tlen = idx - start;
        if (tlen >= TOK_MAX) {
            tokens[count][0] = '#';
            tokens[count][1] = '\0';
        } else {
            memcpy(tokens[count], line + start, tlen);
            tokens[count][tlen] = '\0';
        }
        count += 1;
    }
    return count;
}

bool is_ident(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len < 1 || len > 32) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || out == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0) {
        return false;
    }
    long long sign = 1;
    size_t idx = 0;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    } else if (text[0] == '+') {
        idx = 1;
    }
    if (idx >= len) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (idx < len) {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > MAX_INT) {
            return false;
        }
        digits += 1;
        idx += 1;
    }
    if (digits == 0) {
        return false;
    }
    *out = sign * value;
    return true;
}

bool parse_range(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
