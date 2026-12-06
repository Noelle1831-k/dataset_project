#include "util.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

char *fmt_double(double x, char *out, int cap) {
    char raw[64];
    char digits[104];
    int nd = 0;
    int dot = -1;
    if (!(x >= 0.0) || x > 1e8) {
        snprintf(out, (size_t)cap, "0.00");
        return out;
    }
    snprintf(raw, sizeof(raw), "%.101f", x);
    for (const char *p = raw; *p != '\0'; p++) {
        if (*p == '.') {
            dot = nd;
        } else if (*p >= '0' && *p <= '9' && nd < 100) {
            digits[nd++] = *p;
        }
    }
    long long ip = 0;
    for (int j = 0; j < dot; j++) {
        ip = ip * 10 + (digits[j] - '0');
    }
    int f0 = nd > dot ? digits[dot] - '0' : 0;
    int f1 = nd > dot + 1 ? digits[dot + 1] - '0' : 0;
    if (nd > dot + 2 && digits[dot + 2] >= '5') {
        f1 += 1;
    }
    if (f1 >= 10) {
        f1 -= 10;
        f0 += 1;
    }
    if (f0 >= 10) {
        f0 -= 10;
        ip += 1;
    }
    snprintf(out, (size_t)cap, "%lld.%d%d", ip, f0, f1);
    return out;
}

int parse_int(const char *tok, int *ok) {
    *ok = 0;
    if (tok == NULL || *tok == '\0') {
        return 0;
    }
    const char *p = tok;
    int sign = 1;
    if (*p == '-' || *p == '+') {
        sign = *p == '-' ? -1 : 1;
        p += 1;
    }
    int nd = 0;
    while (p[nd] >= '0' && p[nd] <= '9') {
        nd += 1;
    }
    if (nd == 0 || p[nd] != '\0' || nd > 9) {
        return 0;
    }
    *ok = 1;
    return sign * atoi(p);
}

int split_line(const char *line, char parts[][MAX_ID_LEN + 8], int max_parts) {
    int nparts = 0;
    while (*line != '\0') {
        while (*line == ' ' || *line == '\t') {
            line += 1;
        }
        if (*line == '\0' || nparts >= max_parts) {
            break;
        }
        int len = 0;
        while (*line != ' ' && *line != '\t' && *line != '\0') {
            if (len < MAX_ID_LEN + 2) {
                parts[nparts][len] = *line;
                len += 1;
            }
            line += 1;
        }
        parts[nparts][len] = '\0';
        nparts += 1;
    }
    return nparts;
}
