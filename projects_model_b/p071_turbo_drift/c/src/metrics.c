#include "common.h"

static int int64_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

static int64_t percentile_value(const int64_t *values, int count, int64_t pct) {
    if (count == 0) return 0;
    int index = (int)(((int64_t)count - 1) * pct / 100);
    return values[index];
}

static int64_t median_value(const int64_t *values, int count) {
    if (count == 0) return 0;
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

void met_evaluate(const Registry *reg, Metrics *metrics) {
    int64_t values[TD_MAX_CARS];
    int count = reg->count;
    int64_t total = 0;
    int64_t alerts = 0;
    for (int i = 0; i < count; ++i) {
        values[i] = reg->cars[i].best;
        total += values[i];
        if (reg->cars[i].alert) alerts += 1;
    }
    qsort(values, (size_t)count, sizeof(int64_t), int64_compare);
    metrics->cars = count;
    metrics->runs = reg->runs;
    metrics->best = count == 0 ? 0 : values[count - 1];
    metrics->total = total;
    metrics->mean = count == 0 ? 0 : total / count;
    metrics->median = median_value(values, count);
    metrics->p90 = percentile_value(values, count, 90);
    metrics->alerts = alerts;
}

void met_render_report(const Metrics *metrics, char *buffer, size_t size) {
    snprintf(buffer, size,
             "REPORT cars=%" PRId64 " runs=%" PRId64 " best=%" PRId64
             " total=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " alerts=%" PRId64,
             metrics->cars, metrics->runs, metrics->best, metrics->total,
             metrics->mean, metrics->median, metrics->p90, metrics->alerts);
}

void met_render_rank(const RankRow *row, char *buffer, size_t size) {
    snprintf(buffer, size,
             "RANK rank=%" PRId64 " car=%s best=%" PRId64
             " total=%" PRId64 " runs=%" PRId64,
             row->rank, row->car, row->best, row->total, row->runs);
}
