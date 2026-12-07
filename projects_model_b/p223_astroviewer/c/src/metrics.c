#include "common.h"

int64_t met_trunc_div(int64_t num, int64_t den) {
    if (den <= 0) {
        return 0;
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}

int64_t met_median(const int64_t *values, int count) {
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return met_trunc_div(values[count / 2 - 1] + values[count / 2], 2);
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    int64_t n = (int64_t)count;
    int64_t rank = (pct * n + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > n) {
        rank = n;
    }
    return values[rank - 1];
}

static int met_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

StatusCode met_evaluate(const Registry *reg, Report *out) {
    int64_t mags[ASTRA_CAPACITY];
    int count = reg->live;
    memset(out, 0, sizeof *out);
    if (count == 0) {
        return ST_EMPTY;
    }
    int64_t total_sum = 0;
    for (int i = 0; i < count; ++i) {
        mags[i] = reg->items[i].mag;
        total_sum += mags[i];
    }
    qsort(mags, (size_t)count, sizeof(int64_t), met_cmp_i64);
    out->total = (int64_t)count;
    out->mean_x100 = met_trunc_div(total_sum * 100, out->total);
    out->median = met_median(mags, count);
    out->p90 = met_percentile(mags, count, 90);
    for (int i = 0; i < count; ++i) {
        if (dom_is_visible(&reg->items[i])) {
            out->visible += 1;
        }
        int64_t delta = mags[i] - out->median;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > OUTLIER_DELTA) {
            out->outliers += 1;
        }
    }
    for (int k = 0; k < KIND_COUNT; ++k) {
        out->counts[k] = (int64_t)reg_count_of(reg, (KindId)k);
    }
    return ST_OK;
}

StatusCode met_run_report(const Registry *reg, TokenList *tokens, Fault *fault) {
    Report report;
    if (tokens->count != 0) {
        fault_raise(fault, "SYNTAX");
        return ST_BAD_ARG;
    }
    if (met_evaluate(reg, &report) != ST_OK) {
        fault_raise(fault, "EMPTY");
        return ST_EMPTY;
    }
    printf("OK REPORT total=%" PRId64 " stars=%" PRId64 " planets=%" PRId64
           " galaxies=%" PRId64 " nebulas=%" PRId64 " clusters=%" PRId64 "\n",
           report.total, report.counts[0], report.counts[1],
           report.counts[2], report.counts[3], report.counts[4]);
    printf("STAT mag_mean_x100=%" PRId64 " mag_median_x10=%" PRId64
           " p90_x10=%" PRId64 " visible=%" PRId64 " faint=%" PRId64
           " outliers=%" PRId64 "\n",
           report.mean_x100, report.median, report.p90, report.visible,
           report.total - report.visible, report.outliers);
    printf("END REPORT\n");
    return ST_OK;
}
