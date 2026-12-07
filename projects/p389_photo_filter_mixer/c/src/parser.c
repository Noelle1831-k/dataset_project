#include "app.h"

int split_line(char *line, char toks[][TOK_LEN], int max_toks) {
    int nt = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && (line[i] == ' ' || line[i] == '\t' ||
                           line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        size_t start = i;
        while (i < len && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        size_t span = i - start;
        if (span >= TOK_LEN) {
            span = TOK_LEN - 1;
        }
        memcpy(toks[nt], line + start, span);
        toks[nt][span] = '\0';
        nt += 1;
        if (nt >= max_toks) {
            break;
        }
    }
    return nt;
}

bool parse_int(const char *tok, int lo, int hi, int *out) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    const char *p = tok;
    bool neg = false;
    if (*p == '-') {
        neg = true;
        p += 1;
    } else if (*p == '+') {
        p += 1;
    }
    if (*p == '\0') {
        return false;
    }
    long long val = 0;
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return false;
        }
        val = val * 10 + (*p - '0');
        if (val > 4000000000LL) {
            return false;
        }
        p += 1;
    }
    if (neg) {
        val = -val;
    }
    if (val < lo || val > hi) {
        return false;
    }
    *out = (int)val;
    return true;
}

bool parse_ident(const char *tok, char *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 15) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    memcpy(out, tok, len + 1);
    return true;
}
