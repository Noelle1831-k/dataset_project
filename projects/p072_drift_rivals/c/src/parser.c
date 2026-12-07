#include "app.h"

/* Line tokenizer plus strict integer and argument validation helpers. */

int split_tokens(char *line, char **toks, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0' && count < max_tokens) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        toks[count] = p;
        count += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r'
                && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

int to_int(const char *tok, long long *out) {
    const char *p = tok;
    int negative = 0;
    long long value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (p[0] == '+' || p[0] == '-') {
        negative = p[0] == '-';
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        value = value * 10 + (*p - '0');
        if (value > 1000000000000000LL) {
            return 0;
        }
        p += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int in_range(long long value, long long lo, long long hi) {
    if (value < lo) {
        return 0;
    }
    if (value > hi) {
        return 0;
    }
    return 1;
}

int is_name(const char *tok) {
    size_t i;
    size_t len;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len >= NAME_MAX) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

long long tdiv(long long num, long long den) {
    if (den <= 0) {
        return 0;
    }
    return num / den;
}
