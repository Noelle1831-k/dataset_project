#include "common.h"

#define MET_CAP 16

static void sort_values(int64_t *vals, int n) {
    int i;
    for (i = 1; i < n; i++) {
        int64_t key = vals[i];
        int pos = i;
        while (pos > 0 && vals[pos - 1] > key) {
            vals[pos] = vals[pos - 1];
            pos--;
        }
        vals[pos] = key;
    }
}

int64_t met_mean(const int64_t *vals, int n) {
    int64_t total = 0;
    int i;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        total += vals[i];
    }
    return total / n;
}

int64_t met_median(const int64_t *vals, int n) {
    int64_t ordered[MET_CAP];
    int i;
    if (n <= 0) {
        return 0;
    }
    if (n > MET_CAP) {
        n = MET_CAP;
    }
    for (i = 0; i < n; i++) {
        ordered[i] = vals[i];
    }
    sort_values(ordered, n);
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    return (ordered[n / 2 - 1] + ordered[n / 2]) / 2;
}

int64_t met_max(const int64_t *vals, int n) {
    int64_t best;
    int i;
    if (n <= 0) {
        return 0;
    }
    best = vals[0];
    for (i = 1; i < n; i++) {
        if (vals[i] > best) {
            best = vals[i];
        }
    }
    return best;
}

int64_t met_percentile(const int64_t *vals, int n, int64_t pct) {
    int64_t ordered[MET_CAP];
    int64_t rank;
    int i;
    if (n <= 0) {
        return 0;
    }
    if (n > MET_CAP) {
        n = MET_CAP;
    }
    if (pct < 0) {
        pct = 0;
    }
    if (pct > 100) {
        pct = 100;
    }
    for (i = 0; i < n; i++) {
        ordered[i] = vals[i];
    }
    sort_values(ordered, n);
    rank = (pct * n + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > n) {
        rank = n;
    }
    return ordered[rank - 1];
}

int64_t met_spread(const int64_t *vals, int n) {
    int64_t high;
    int64_t low;
    int i;
    if (n <= 0) {
        return 0;
    }
    high = vals[0];
    low = vals[0];
    for (i = 1; i < n; i++) {
        if (vals[i] > high) {
            high = vals[i];
        }
        if (vals[i] < low) {
            low = vals[i];
        }
    }
    return high - low;
}

void met_render_stats(const RegIndex *reg, const DomMatch *match, const JrLog *log) {
    int64_t vals[DOM_MAX_TEAMS];
    int n = reg_discipline_values(reg, vals, DOM_MAX_TEAMS);
    const char *top = reg_top(reg);
    (void)log;
    printf("STATS flags=%" PRId64 " fouls=%" PRId64 " cards=%" PRId64
           " goals=%" PRId64 " alerts=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " max=%" PRId64 " top=%s\n",
           match->flags, match->fouls, match->cards, match->goals, match->alerts,
           met_mean(vals, n), met_median(vals, n), met_max(vals, n),
           top[0] == '\0' ? "-" : top);
}

void met_render_query(int64_t hits, const char *field, const char *value) {
    printf("QUERY %" PRId64 " %s=%s\n", hits, field, value);
}
