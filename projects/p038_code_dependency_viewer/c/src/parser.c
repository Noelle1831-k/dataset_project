#include "app.h"

void tokenize_line(const char *line, Tokens *out) {
    size_t i = 0;
    size_t len = 0;
    out->count = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0 && out->count < MAX_TOKENS) {
                out->item[out->count][len] = '\0';
                out->count += 1;
            }
            len = 0;
            i += 1;
            continue;
        }
        if (len < MAX_TOKEN_LEN && out->count < MAX_TOKENS) {
            out->item[out->count][len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0 && out->count < MAX_TOKENS) {
        out->item[out->count][len] = '\0';
        out->count += 1;
    }
}

bool ident_ok(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len > 32) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        bool is_digit = ch >= '0' && ch <= '9';
        bool is_upper = ch >= 'A' && ch <= 'Z';
        bool is_lower = ch >= 'a' && ch <= 'z';
        if (!(is_digit || is_upper || is_lower || ch == '_' || ch == '-')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_ll(const char *tok, long long lo, long long hi, long long *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i >= len) {
        return false;
    }
    if (len - i > 9) {
        return false;
    }
    long long val = 0;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (long long)(ch - '0');
        i += 1;
    }
    if (neg) {
        val = -val;
    }
    if (val < lo || val > hi) {
        return false;
    }
    *out = val;
    return true;
}

bool is_kind(const char *tok) {
    return strcmp(tok, "MOD") == 0 || strcmp(tok, "CLASS") == 0;
}

bool is_filter(const char *tok) {
    return strcmp(tok, "MOD") == 0 || strcmp(tok, "CLASS") == 0
        || strcmp(tok, "ALL") == 0;
}
