#include "common.h"

static int compare_values(const void *left, const void *right) {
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

void met_compute(const Workspace *records, int count, Metrics *metrics) {
    metrics->count = count;
    for (int index = 0; index < count; index++) {
        metrics->values[index] = dom_utilization_bps(&records[index]);
    }
    qsort(metrics->values, (size_t)count, sizeof(int64_t), compare_values);
}

int64_t met_mean(const Metrics *metrics) {
    if (metrics->count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < metrics->count; index++) {
        total += metrics->values[index];
    }
    return total / (int64_t)metrics->count;
}

int64_t met_median(const Metrics *metrics) {
    if (metrics->count == 0) {
        return 0;
    }
    return metrics->values[(metrics->count - 1) / 2];
}

int64_t met_p90(const Metrics *metrics) {
    if (metrics->count == 0) {
        return 0;
    }
    return metrics->values[(9 * metrics->count - 1) / 10];
}

void met_alerts(const Metrics *metrics, int *over, int *under) {
    *over = 0;
    *under = 0;
    for (int index = 0; index < metrics->count; index++) {
        if (metrics->values[index] >= 9000) {
            (*over)++;
        } else if (metrics->values[index] < 4000) {
            (*under)++;
        }
    }
}

void met_render_report(const Metrics *metrics, const Totals *totals,
                       char *buffer, size_t size) {
    int over = 0;
    int under = 0;
    met_alerts(metrics, &over, &under);
    int64_t utilization = 0;
    if (totals->seats > 0) {
        utilization = totals->occupied * 10000 / totals->seats;
    }
    snprintf(buffer, size,
             "OK REPORT count=%d seats=%" PRId64 " occupied=%" PRId64
             " utilization_bps=%" PRId64 " mean_bps=%" PRId64
             " median_bps=%" PRId64 " p90_bps=%" PRId64
             " over=%d under=%d",
             totals->count, totals->seats, totals->occupied, utilization,
             met_mean(metrics), met_median(metrics), met_p90(metrics), over, under);
}
