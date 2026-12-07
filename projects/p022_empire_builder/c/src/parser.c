#include "app.h"

const long long MAX_RESOURCE = 1000000000LL;
const long long MAX_COUNT = 1000LL;
const long long MAX_GARRISON = 1000000LL;
const long long MAX_TICKS = 1000LL;

void tokenize_line(const char *line, TokenList *out) {
    char cur[TOKEN_MAX];
    int len = 0;
    int i = 0;
    out->count = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        bool sep = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (sep) {
            if (len > 0) {
                cur[len] = '\0';
                if (out->count < MAX_TOKENS) {
                    strcpy(out->tokens[out->count], cur);
                    out->count++;
                }
                len = 0;
            }
        } else if (len < TOKEN_MAX - 1) {
            cur[len] = ch;
            len++;
        }
        i++;
    }
    if (len > 0) {
        cur[len] = '\0';
        if (out->count < MAX_TOKENS) {
            strcpy(out->tokens[out->count], cur);
            out->count++;
        }
    }
}

bool parse_int_token(const char *tok, long long *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    if (start >= len) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < len; i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000000LL) {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    *out = sign * value;
    return true;
}

bool parse_bounded_token(const char *tok, long long low, long long high,
                         long long *out) {
    long long value = 0;
    if (!parse_int_token(tok, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_name_token(const char *tok, char *out, size_t out_size) {
    size_t len = strlen(tok);
    if (len == 0 || len > NAME_MAX_LEN) {
        return false;
    }
    if (out_size <= len) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    strcpy(out, tok);
    return true;
}
