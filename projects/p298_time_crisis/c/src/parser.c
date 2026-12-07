#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\v' || ch == '\f';
}

int tokenize(const char *line, Tokens *tokens) {
    tokens->count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            break;
        }
        int len = 0;
        int truncated = 0;
        while (line[pos] != '\0' && !is_space(line[pos])) {
            if (len < MAX_TOKEN - 1) {
                tokens->tokens[tokens->count][len] = line[pos];
                len += 1;
            } else {
                truncated = 1;
            }
            pos += 1;
        }
        tokens->tokens[tokens->count][len] = '\0';
        if (truncated) {
            strcpy(tokens->tokens[tokens->count], "$");
        }
        tokens->count += 1;
    }
    return tokens->count;
}

void token_upper(const char *src, char *dst, int size) {
    int pos = 0;
    while (src[pos] != '\0' && pos < size - 1) {
        char ch = src[pos];
        if (ch >= 'a' && ch <= 'z') {
            dst[pos] = (char)(ch - 32);
        } else {
            dst[pos] = ch;
        }
        pos += 1;
    }
    dst[pos] = '\0';
}

int parse_int(const char *tok, long long *value) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int pos = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        pos = 1;
        if (tok[pos] == '\0') {
            return 0;
        }
    }
    long long acc = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 1000000000LL) {
            return 0;
        }
        pos += 1;
    }
    *value = acc * sign;
    return 1;
}

int parse_range(const char *tok, int low, int high, int *value) {
    long long parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int valid_id(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 8) {
        return 0;
    }
    size_t pos = 0;
    while (pos < len) {
        char ch = tok[pos];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_')) {
            return 0;
        }
        pos += 1;
    }
    return 1;
}
