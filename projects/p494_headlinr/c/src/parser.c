#include "app.h"

void copy_str(char *dst, const char *src, int cap) {
    int i = 0;
    if (cap <= 0) {
        return;
    }
    while (src[i] != '\0' && i < cap - 1) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return 1;
    }
    return 0;
}

int split_line(const char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int count = 0;
    int pos = 0;
    int len = 0;
    char cur[TOKEN_SIZE];
    len = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (is_space_char(ch)) {
            if (len > 0) {
                cur[len] = '\0';
                if (count < max_tokens) {
                    copy_str(tokens[count], cur, TOKEN_SIZE);
                    count += 1;
                }
                len = 0;
            }
            pos += 1;
            continue;
        }
        if (len < TOKEN_SIZE - 1) {
            cur[len] = ch;
            len += 1;
        }
        pos += 1;
    }
    if (len > 0 && count < max_tokens) {
        cur[len] = '\0';
        copy_str(tokens[count], cur, TOKEN_SIZE);
        count += 1;
    }
    return count;
}

int is_ident(const char *tok) {
    int n = (int)strlen(tok);
    int i = 0;
    if (n < 1 || n > 32) {
        return 0;
    }
    for (i = 0; i < n; i += 1) {
        char ch = tok[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (lower || upper || digit) {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_uint(const char *tok, int lo, int hi, int *out) {
    int n = (int)strlen(tok);
    int i = 0;
    int value = 0;
    if (n < 1 || n > 9) {
        return 0;
    }
    for (i = 0; i < n; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    for (i = 0; i < n; i += 1) {
        value = value * 10 + (tok[i] - '0');
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_flag(const char *tok) {
    if (strcmp(tok, "0") == 0) {
        return 0;
    }
    if (strcmp(tok, "1") == 0) {
        return 1;
    }
    return -1;
}

void parse_upper(const char *tok, char *out) {
    int i = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 32);
        } else {
            out[i] = ch;
        }
        i += 1;
    }
    out[i] = '\0';
}
