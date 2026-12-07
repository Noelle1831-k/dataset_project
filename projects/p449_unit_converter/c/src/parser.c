#include "app.h"

const char *DIM_TABLE[5] = {"length", "mass", "volume", "temp", "time"};
const char *DIM_SORTED[5] = {"length", "mass", "temp", "time", "volume"};

void split_line(const char *line, char toks[][TOK_LEN], int *ntok, int max) {
    int n = 0;
    int len = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                if (n < max) {
                    toks[n][len] = '\0';
                    n += 1;
                }
                len = 0;
            }
        } else {
            if (n < max && len < TOK_LEN - 1) {
                toks[n][len] = ch;
                len += 1;
            }
        }
        i += 1;
    }
    if (len > 0 && n < max) {
        toks[n][len] = '\0';
        n += 1;
    }
    *ntok = n;
}

bool parse_signed_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (tok[0] == '+') {
        pos = 1;
    } else if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    }
    size_t digits = strlen(tok + pos);
    if (digits == 0 || digits > 12) {
        return false;
    }
    long long mag = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        mag = mag * 10 + (long long)(ch - '0');
        pos += 1;
    }
    *out = (long long)sign * mag;
    return true;
}

bool parse_name(const char *tok, char *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > (size_t)UNIT_NAME_MAX) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    size_t i = 1;
    while (i < len) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || digit || ch == '_')) {
            return false;
        }
        i += 1;
    }
    strncpy(out, tok, TOK_LEN - 1);
    out[TOK_LEN - 1] = '\0';
    return true;
}

bool parse_dim(const char *tok, char *out) {
    int i = 0;
    while (i < 5) {
        if (strcmp(tok, DIM_TABLE[i]) == 0) {
            strncpy(out, tok, TOK_LEN - 1);
            out[TOK_LEN - 1] = '\0';
            return true;
        }
        i += 1;
    }
    return false;
}

void buf_append(char *out, size_t cap, const char *fmt, ...) {
    size_t used = strlen(out);
    if (used >= cap - 1) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int wrote = vsnprintf(out + used, cap - used, fmt, args);
    va_end(args);
    if (wrote < 0) {
        return;
    }
}
