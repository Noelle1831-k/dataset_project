#include "algo.h"

#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

bool parse_pos_int64(const char *tok, int64_t *out) {
    if (!tok || !tok[0]) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '+') {
        i = 1;
        if (!tok[i]) {
            return false;
        }
    }
    int64_t acc = 0;
    for (; tok[i]; i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
        int d = tok[i] - '0';
        if (acc > (INT64_MAX - d) / 10) {
            return false;
        }
        acc = acc * 10 + d;
    }
    if (acc <= 0) {
        return false;
    }
    *out = acc;
    return true;
}

static int cmp_int64_asc(const void *a, const void *b) {
    int64_t va = *(const int64_t *)a;
    int64_t vb = *(const int64_t *)b;
    if (va < vb) {
        return -1;
    }
    if (va > vb) {
        return 1;
    }
    return 0;
}

static int64_t count_outliers_arr(int64_t *vals, int n, int64_t threshold) {
    int64_t outliers = 0;
    int idx = 0;
    while (idx < n) {
        if (vals[idx] > threshold) {
            outliers += 1;
        }
        idx += 1;
    }
    return outliers;
}

RangeResult compute_range_stats(const Expense *expenses, size_t len, int64_t lo, int64_t hi) {
    RangeResult res = {0, 0, 0, 0};
    for (size_t i = 0; i < len; i++) {
        const Expense *exp = &expenses[i];
        if (!exp->active) {
            continue;
        }
        if (exp->cents >= lo && exp->cents <= hi) {
            if (res.count == 0) {
                res.lo_seen = exp->cents;
                res.hi_seen = exp->cents;
            } else {
                if (exp->cents < res.lo_seen) {
                    res.lo_seen = exp->cents;
                }
                if (exp->cents > res.hi_seen) {
                    res.hi_seen = exp->cents;
                }
            }
            res.count += 1;
            res.total += exp->cents;
        }
    }
    return res;
}

StatsResult compute_summary_stats(const Expense *expenses, size_t len) {
    StatsResult res = {false, 0, 0, 0, 0, 0};
    if (len == 0) {
        return res;
    }
    int64_t *vals = malloc(len * sizeof(int64_t));
    if (!vals) {
        exit(1);
    }
    int n = 0;
    int64_t total = 0;
    for (size_t i = 0; i < len; i++) {
        if (expenses[i].active) {
            vals[n] = expenses[i].cents;
            total += expenses[i].cents;
            n += 1;
        }
    }
    if (n == 0) {
        free(vals);
        return res;
    }
    qsort(vals, (size_t)n, sizeof(int64_t), cmp_int64_asc);
    int64_t mean = total / n;
    int mid = n / 2;
    int64_t median = (n % 2 == 1) ? vals[mid] : ((vals[mid - 1] + vals[mid]) / 2);
    int64_t threshold = mean * 2;
    int64_t outliers = count_outliers_arr(vals, n, threshold);
    free(vals);
    res.valid = true;
    res.count = n;
    res.total = total;
    res.mean = mean;
    res.median = median;
    res.outliers = outliers;
    return res;
}

int cmp_cat_name(const void *a, const void *b) {
    const CategoryStat *ca = *(const CategoryStat *const *)a;
    const CategoryStat *cb = *(const CategoryStat *const *)b;
    return strcmp(ca->category, cb->category);
}

int cmp_cat_top(const void *a, const void *b) {
    const CategoryStat *ca = *(const CategoryStat *const *)a;
    const CategoryStat *cb = *(const CategoryStat *const *)b;
    if (ca->spent != cb->spent) {
        return (ca->spent > cb->spent) ? -1 : 1;
    }
    return strcmp(ca->category, cb->category);
}
