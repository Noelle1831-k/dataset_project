#include "app.h"

bool tokenize_line(const char *line, TokenList *out) {
    out->count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            pos += 1;
            continue;
        }
        size_t start = pos;
        while (line[pos] != '\0') {
            char cur = line[pos];
            if (cur == ' ' || cur == '\t' || cur == '\r' || cur == '\n') {
                break;
            }
            pos += 1;
        }
        size_t width = pos - start;
        if (width > 64) {
            return false;
        }
        if (out->count >= TOKEN_MAX) {
            return false;
        }
        memcpy(out->items[out->count], line + start, width);
        out->items[out->count][width] = '\0';
        out->count += 1;
    }
    return true;
}

bool parse_bounded(const char *token, long long low, long long high, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
        if (token[1] == '\0') {
            return false;
        }
    }
    if (strlen(token) - index > 12) {
        return false;
    }
    long long total = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        index += 1;
    }
    if (negative) {
        total = -total;
    }
    if (total < low || total > high) {
        return false;
    }
    *out = total;
    return true;
}

bool parse_ident(const char *token, char *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t width = strlen(token);
    if (width > 32) {
        return false;
    }
    for (size_t i = 0; i < width; i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    memcpy(out, token, width);
    out[width] = '\0';
    return true;
}
