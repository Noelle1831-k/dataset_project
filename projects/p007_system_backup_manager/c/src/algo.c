#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "algo.h"

int snap_is_full(const Snap *s) {
    return s->is_full != 0;
}

void snap_label(const Snap *s, char *buf, size_t cap) {
    if (snap_is_full(s)) {
        snprintf(buf, cap, "F");
        return;
    }
    snprintf(buf, cap, "I%d", s->parent);
}

long long snap_savings(const Snap *s) {
    if (s->logical <= s->stored) {
        return 0;
    }
    return s->logical - s->stored;
}

int volume_ratio(const Volume *v) {
    return v->comp == 1 ? 35 : 0;
}

int volume_has_full(const Volume *v) {
    int i = 0;
    for (i = 0; i < v->count; i++) {
        if (v->snaps[i].is_full != 0) {
            return 1;
        }
    }
    return 0;
}

void volume_totals(const Volume *v, long long *logical, long long *stored) {
    long long l = 0;
    long long s = 0;
    int i = 0;
    for (i = 0; i < v->count; i++) {
        l += v->snaps[i].logical;
        s += v->snaps[i].stored;
    }
    *logical = l;
    *stored = s;
}

long long volume_savings(const Volume *v) {
    long long logical = 0;
    long long stored = 0;
    volume_totals(v, &logical, &stored);
    return logical - stored;
}

int parse_uint(const char *text, long long *out) {
    size_t start = 0;
    size_t len = strlen(text);
    long long value = 0;
    size_t i = 0;
    if (len > 0 && text[0] == '+') {
        start = 1;
    }
    if (start >= len) {
        return 0;
    }
    for (i = start; i < len; i++) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 9000000000000000000LL) {
            return 0;
        }
    }
    *out = value;
    return 1;
}

long long stored_bytes(long long logical, int ratio) {
    return (logical * (100 - ratio)) / 100;
}

long long compression_gain(long long size, int ratio) {
    return size - stored_bytes(size, ratio);
}

int restore_cost(const Volume *v, long long sid, long long *cost) {
    long long cursor = 0;
    if (sid < 1 || sid > (long long)v->count) {
        return 0;
    }
    *cost = v->snaps[sid - 1].logical;
    cursor = sid - 2;
    while (cursor >= 0) {
        const Snap *prev = &v->snaps[cursor];
        if (prev->is_full) {
            break;
        }
        *cost += prev->stored;
        cursor -= 1;
    }
    return 1;
}

long long checksum(long long cost, long long logical) {
    return (cost * 31 + logical) % MOD_CHECKSUM;
}

int limit_clamp(long long limit, long long *cap) {
    if (limit < 1) {
        return 0;
    }
    *cap = limit > 50 ? 50 : limit;
    return 1;
}

Volume *rank_best(Volume **vols, int n) {
    Volume *best = NULL;
    long long best_val = 0;
    int i = 0;
    for (i = 0; i < n; i++) {
        Volume *v = vols[i];
        long long val = volume_savings(v);
        if (best == NULL) {
            best = v;
            best_val = val;
            continue;
        }
        if (val > best_val) {
            best = v;
            best_val = val;
        } else if (val == best_val && v->num < best->num) {
            best = v;
        }
    }
    return best;
}

int split_tokens(const char *line, char tokens[MAX_TOKENS][32], int *ntok) {
    size_t i = 0;
    size_t len = strlen(line);
    int n = 0;
    while (i < len) {
        size_t start = 0;
        size_t width = 0;
        while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i++;
        }
        if (i >= len) {
            break;
        }
        start = i;
        while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            i++;
        }
        if (n >= MAX_TOKENS) {
            return -1;
        }
        width = i - start;
        if (width >= sizeof(tokens[0]) - 1) {
            return -1;
        }
        memcpy(tokens[n], line + start, width);
        tokens[n][width] = '\0';
        n++;
    }
    *ntok = n;
    return 0;
}

int is_blank(const char *line) {
    size_t i = 0;
    for (i = 0; line[i] != '\0'; i++) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return 0;
        }
    }
    return 1;
}
