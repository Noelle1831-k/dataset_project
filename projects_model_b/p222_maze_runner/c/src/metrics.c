#include "common.h"

static int metrics_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static void metrics_sorted(const int64_t *values, int count, int64_t *out) {
    int i;
    for (i = 0; i < count; i += 1) {
        out[i] = values[i];
    }
    qsort(out, (size_t)count, sizeof(int64_t), metrics_cmp_i64);
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    int i;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_STARS];
    int mid;
    if (count <= 0) {
        return 0;
    }
    metrics_sorted(values, count, ordered);
    mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    int64_t ordered[MAX_STARS];
    int index;
    if (count <= 0) {
        return 0;
    }
    metrics_sorted(values, count, ordered);
    index = (pct * (count - 1)) / 100;
    return ordered[index];
}

void met_score(const Registry *reg, int64_t *base, int64_t *bonus,
               int64_t *total) {
    int64_t budget;
    int64_t extra;
    *base = reg->stars * 120;
    *bonus = 0;
    if (reg->finished) {
        budget = (int64_t)(reg->rows + reg->cols) * 4;
        extra = budget - reg->steps * 2;
        if (extra < 0) {
            extra = 0;
        }
        *bonus = (int64_t)reg->level * 50 + extra;
    }
    *total = *base + *bonus - reg->steps * 3;
    if (*total < 0) {
        *total = 0;
    }
}

void met_print_state(const Registry *reg) {
    int64_t base;
    int64_t bonus;
    int64_t total;
    met_score(reg, &base, &bonus, &total);
    printf("STATE level=%d at=%d,%d steps=%" PRId64
           " stars=%" PRId64 "/%" PRId64 " finished=%d score=%" PRId64
           "\n",
           reg->level, reg->row, reg->col, reg->steps, reg->stars,
           reg->star_total, reg->finished ? 1 : 0, total);
}

void met_print_score(const Registry *reg) {
    int64_t base;
    int64_t bonus;
    int64_t total;
    met_score(reg, &base, &bonus, &total);
    printf("SCORE level=%d stars=%" PRId64 " steps=%" PRId64
           " finished=%d base=%" PRId64 " bonus=%" PRId64
           " total=%" PRId64 "\n",
           reg->level, reg->stars, reg->steps, reg->finished ? 1 : 0,
           base, bonus, total);
}

void met_print_stats(const Registry *reg) {
    printf("STATS moves=%" PRId64 " collects=%" PRId64 " undos=%" PRId64
           " stars=%" PRId64 " mean=%" PRId64 " median=%" PRId64
           " p95=%" PRId64 "\n",
           reg->moves, reg->collects, reg->undos, reg->stars,
           met_mean(reg->distances, reg->distance_count),
           met_median(reg->distances, reg->distance_count),
           met_percentile(reg->distances, reg->distance_count, 95));
}
