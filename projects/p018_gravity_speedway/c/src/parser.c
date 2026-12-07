#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int len = 0;
    for (int i = 0; line[i] != '\0'; ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                tokens[count][len] = '\0';
                count += 1;
                len = 0;
                if (count >= max_tokens) {
                    return count;
                }
            }
        } else if (len < TOKEN_MAX - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
    }
    if (len > 0 && count < max_tokens) {
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    int len = (int)strlen(tok);
    if (len == 0) {
        return false;
    }
    int i = 0;
    bool neg = false;
    char head = tok[0];
    if (head == '+' || head == '-') {
        neg = head == '-';
        i = 1;
    }
    if (i >= len) {
        return false;
    }
    long long val = 0;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > 2000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = (int)(neg ? -val : val);
    return true;
}

bool parse_id(const char *tok, char *out) {
    int len = (int)strlen(tok);
    if (len == 0 || len > ID_MAX) {
        return false;
    }
    for (int i = 0; i < len; ++i) {
        char ch = tok[i];
        bool good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9');
        if (!good && ch != '_' && ch != '-') {
            return false;
        }
    }
    for (int i = 0; i < len; ++i) {
        out[i] = tok[i];
    }
    out[len] = '\0';
    return true;
}

bool arity_ok(int count, int want) {
    return count == want;
}

int read_bounded(const char *tok, int lo, int hi, int *out, const char **err) {
    int val = 0;
    if (!parse_int(tok, &val)) {
        *err = "ERR ARGS";
        return 1;
    }
    if (val < lo || val > hi) {
        *err = "ERR RANGE";
        return 2;
    }
    *out = val;
    return 0;
}

void emit_line(const char *text) {
    printf("%s\n", text);
}

void lines_clear(Lines *out) {
    out->count = 0;
}

bool push_line(Lines *out, const char *text) {
    if (out->count >= LINE_COUNT) {
        return false;
    }
    snprintf(out->rows[out->count], LINE_MAX_LEN, "%s", text);
    out->count += 1;
    return true;
}
