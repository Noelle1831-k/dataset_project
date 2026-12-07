/* Tokenizing and integer parsing helpers for the layout engine. */

#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_line(char *line, char **tokens, int max) {
    int n = 0;
    char *p = line;
    while (*p != '\0') {
        while (is_space(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= max) {
            break;
        }
        tokens[n] = p;
        n += 1;
        while (*p != '\0' && !is_space(*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

int parse_int(const char *tok, long long *out) {
    long long value = 0;
    long long sign = 1;
    int pos = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (tok[pos] == '\0') {
        return 0;
    }
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > MAXINT) {
            return 0;
        }
        pos += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_args(char **tokens, int lo, int hi, long long *out, int max) {
    int idx = lo;
    int count = 0;
    while (idx < hi) {
        long long value = 0;
        if (count >= max) {
            return 0;
        }
        if (!parse_int(tokens[idx], &value)) {
            return 0;
        }
        out[count] = value;
        count += 1;
        idx += 1;
    }
    return 1;
}

int in_range(long long value, long long lo, long long hi) {
    return value >= lo && value <= hi;
}

int parse_id(const char *tok) {
    int len = 0;
    if (tok == NULL) {
        return 0;
    }
    while (tok[len] != '\0') {
        char ch = tok[len];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return 0;
        }
        len += 1;
    }
    if (len < 1 || len > ID_MAX) {
        return 0;
    }
    return 1;
}

const char *validate_box(long long x, long long y, long long w, long long h,
                         int cw, int ch) {
    if (w < 1 || h < 1) {
        return "RANGE";
    }
    if (x < 0 || y < 0) {
        return "BOUNDS";
    }
    if (x + w > (long long)cw || y + h > (long long)ch) {
        return "BOUNDS";
    }
    return "OK";
}
