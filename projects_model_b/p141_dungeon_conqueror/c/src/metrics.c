#include "common.h"

static int cmp_i64(const void *left, const void *right) {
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

static int64_t mean_of(const int64_t *vals, int n) {
    if (n == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < n; ++i) {
        total += vals[i];
    }
    return total / n;
}

static int64_t median_of(int64_t *vals, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(vals, (size_t)n, sizeof(int64_t), cmp_i64);
    return vals[(n - 1) / 2];
}

static int64_t p90_of(int64_t *vals, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(vals, (size_t)n, sizeof(int64_t), cmp_i64);
    int64_t rank = (9 * (int64_t)n + 9) / 10;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > n) {
        rank = n;
    }
    return vals[rank - 1];
}

static int64_t outlier_count(const int64_t *vals, int n) {
    if (n == 0) {
        return 0;
    }
    int64_t threshold = mean_of(vals, n) * 2;
    int64_t count = 0;
    for (int i = 0; i < n; ++i) {
        if (vals[i] > threshold) {
            count += 1;
        }
    }
    return count;
}

void met_state(Registry *reg, int64_t seq, Outcome *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->lines[out->n], OUT_LINE_LEN,
             "OK REPORT mode=state heroes=%d depth_max=%" PRId64 " seq=%" PRId64,
             reg->n, reg->depth, seq);
    out->n += 1;
    for (int i = 0; i < reg->n; ++i) {
        dom_hero_line(&reg->heroes[i], out->lines[out->n], OUT_LINE_LEN);
        out->n += 1;
    }
    out->status = ST_OK;
}

void met_count(Registry *reg, int64_t seq, Outcome *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->lines[0], OUT_LINE_LEN,
             "OK REPORT mode=count heroes=%d total_gold=%" PRId64
             " depth_max=%" PRId64 " seq=%" PRId64,
             reg->n, reg_total_gold(reg), reg->depth, seq);
    out->n = 1;
    out->status = ST_OK;
}

void met_stats(Registry *reg, Outcome *out) {
    memset(out, 0, sizeof(*out));
    int64_t vals[DOM_MAX_HEROES];
    int64_t median_vals[DOM_MAX_HEROES];
    int64_t p90_vals[DOM_MAX_HEROES];
    int n = 0;
    int64_t peak = 0;
    for (int i = 0; i < reg->n; ++i) {
        vals[n] = reg->heroes[i].score;
        median_vals[n] = vals[n];
        p90_vals[n] = vals[n];
        n += 1;
    }
    for (int i = 0; i < n; ++i) {
        if (vals[i] > peak) {
            peak = vals[i];
        }
    }
    snprintf(out->lines[0], OUT_LINE_LEN,
             "OK REPORT mode=stats n=%d mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " max=%" PRId64 " outliers=%" PRId64,
             n, mean_of(vals, n), median_of(median_vals, n),
             p90_of(p90_vals, n), peak, outlier_count(vals, n));
    out->n = 1;
    out->status = ST_OK;
}
