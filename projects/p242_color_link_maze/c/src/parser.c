#include "app.h"

#include <ctype.h>

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int n = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && isspace((unsigned char)line[i]) != 0) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        int k = 0;
        while (i < len && isspace((unsigned char)line[i]) == 0) {
            if (k < MAX_TOKEN - 1) {
                tokens[n][k] = line[i];
                k += 1;
            }
            i += 1;
        }
        tokens[n][k] = '\0';
        n += 1;
        if (n >= max_tokens) {
            break;
        }
    }
    return n;
}

bool parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t i = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    long long value = 0;
    const long long cap = 1000000000000000LL;
    bool overflow = false;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        long long digit = (long long)(ch - '0');
        if (!overflow) {
            if (value > (cap - digit) / 10) {
                overflow = true;
                value = cap;
            } else {
                value = value * 10 + digit;
            }
        }
        i += 1;
    }
    *out = sign * value;
    return true;
}

bool parse_args(char tokens[][MAX_TOKEN], int n, int start, int count,
                long long out[]) {
    if (start + count != n) {
        return false;
    }
    int i;
    for (i = 0; i < count; i += 1) {
        if (!parse_int(tokens[start + i], &out[i])) {
            return false;
        }
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool dim_ok(long long value) {
    return in_range(value, 1, MAX_DIM);
}

bool color_ok(long long value) {
    return in_range(value, 1, MAX_COLOR);
}

bool cell_ok(int rows, int cols, long long r, long long c) {
    if (!in_range(r, 1, rows)) {
        return false;
    }
    if (!in_range(c, 1, cols)) {
        return false;
    }
    return true;
}

bool parse_path(char tokens[][MAX_TOKEN], int n, int start, int need,
                Coord out[], int *count) {
    if (need < 0 || need % 2 != 0) {
        return false;
    }
    if (start + need != n) {
        return false;
    }
    int pairs = need / 2;
    if (pairs > 512) {
        return false;
    }
    int i;
    for (i = 0; i < pairs; i += 1) {
        long long r = 0;
        long long c = 0;
        if (!parse_int(tokens[start + i * 2], &r)) {
            return false;
        }
        if (!parse_int(tokens[start + i * 2 + 1], &c)) {
            return false;
        }
        if (r < -1000000LL || r > 1000000LL ||
            c < -1000000LL || c > 1000000LL) {
            r = -999999;
            c = -999999;
        }
        out[i].r = (int)r;
        out[i].c = (int)c;
    }
    *count = pairs;
    return true;
}
