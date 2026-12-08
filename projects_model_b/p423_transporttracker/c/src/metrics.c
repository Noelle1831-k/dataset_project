#include "common.h"

#define OUTLIER_BAND_X2 1200

void met_out_init(Out *out) {
    out->count = 0;
    out->lines[0][0] = '\0';
}

void met_add(Out *out, const char *fmt, ...) {
    va_list args;
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], OUT_LINE_MAX, fmt, args);
    va_end(args);
    out->count++;
}

int64_t met_trunc_div(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -(((-total) / count));
}

int64_t met_average(const int64_t *values, int n) {
    int64_t total = 0;
    int i;
    for (i = 0; i < n; i++) {
        total += values[i];
    }
    return met_trunc_div(total, n);
}

static int met_cmp_i64(const void *left, const void *right) {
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

int64_t met_median_x2(const int64_t *values, int n) {
    int64_t copy[MAX_VEHICLES];
    int i;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        copy[i] = values[i];
    }
    qsort(copy, (size_t)n, sizeof(copy[0]), met_cmp_i64);
    if (n % 2 == 1) {
        return copy[n / 2] * 2;
    }
    return copy[n / 2 - 1] + copy[n / 2];
}

int64_t met_p90(const int64_t *values, int n) {
    int64_t copy[MAX_VEHICLES];
    int i;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        copy[i] = values[i];
    }
    qsort(copy, (size_t)n, sizeof(copy[0]), met_cmp_i64);
    return copy[(9 * (n - 1)) / 10];
}

int64_t met_outliers(const int64_t *values, int n) {
    int64_t mid_x2;
    int64_t count = 0;
    int i;
    if (n <= 0) {
        return 0;
    }
    mid_x2 = met_median_x2(values, n);
    for (i = 0; i < n; i++) {
        int64_t distance = values[i] * 2 - mid_x2;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > OUTLIER_BAND_X2) {
            count++;
        }
    }
    return count;
}

StatusCode met_render_report(const Registry *reg, Out *out) {
    const Vehicle *ordered[MAX_VEHICLES];
    int64_t delays[MAX_VEHICLES];
    int64_t scores[MAX_VEHICLES];
    int n;
    int i;
    int64_t max_delay;
    int64_t min_delay;
    if (reg->count == 0) {
        return ST_EMPTY;
    }
    n = reg_sorted(reg, ordered, MAX_VEHICLES);
    met_out_init(out);
    for (i = 0; i < n; i++) {
        delays[i] = ordered[i]->delay_sec;
        scores[i] = dom_score_of(ordered[i]);
    }
    max_delay = delays[0];
    min_delay = delays[0];
    for (i = 1; i < n; i++) {
        if (delays[i] > max_delay) {
            max_delay = delays[i];
        }
        if (delays[i] < min_delay) {
            min_delay = delays[i];
        }
    }
    met_add(out, "COUNT %d", n);
    for (i = 0; i < 3; i++) {
        met_add(out, "MODE %s %" PRId64, dom_mode_name(i), reg_mode_count(reg, i));
    }
    met_add(out, "TOTAL_PASSENGERS %" PRId64, reg_total_passengers(reg));
    met_add(out, "AVG_DELAY %" PRId64, met_average(delays, n));
    met_add(out, "MEDIAN_DELAY_X2 %" PRId64, met_median_x2(delays, n));
    met_add(out, "MAX_DELAY %" PRId64, max_delay);
    met_add(out, "MIN_DELAY %" PRId64, min_delay);
    met_add(out, "AVG_SCORE %" PRId64, met_average(scores, n));
    met_add(out, "P90_DELAY %" PRId64, met_p90(delays, n));
    met_add(out, "OUTLIERS %" PRId64, met_outliers(delays, n));
    return ST_OK;
}
