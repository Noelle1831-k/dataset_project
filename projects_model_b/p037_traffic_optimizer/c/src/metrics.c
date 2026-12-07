#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t total = 0;
    for (int index = 0; index < count; ++index) total += values[index];
    return total / count;
}

int64_t met_median(int64_t *values, int count) {
    if (count <= 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(int64_t *values, int count, int percent) {
    if (count <= 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int index = (count - 1) * percent / 100;
    return values[index];
}

StatusCode met_report(Registry *registry, char *out, size_t cap) {
    int count = 0;
    Road **rows = reg_ordered(registry, &count);
    if (rows == NULL && count > 0) return ST_EMPTY;
    int64_t *congestion = malloc((size_t)(count > 0 ? count : 1) * sizeof(int64_t));
    int64_t *minutes = malloc((size_t)(count > 0 ? count : 1) * sizeof(int64_t));
    if (congestion == NULL || minutes == NULL) {
        free(congestion);
        free(minutes);
        free(rows);
        return ST_EMPTY;
    }
    for (int index = 0; index < count; ++index) {
        congestion[index] = dom_congestion(rows[index]);
        minutes[index] = dom_minutes(rows[index]);
    }
    Counts counts = reg_counts(registry);
    char top[256];
    StatusCode status = srch_render_top(registry, 3, top, sizeof(top));
    if (status != ST_OK) {
        free(congestion);
        free(minutes);
        free(rows);
        return status;
    }
    snprintf(out, cap, "OK REPORT total=%" PRId64 " open=%" PRId64 " closed=%" PRId64
             " mean_congestion_bps=%" PRId64 " median_minutes=%" PRId64 " top=%s",
             counts.total, counts.open, counts.closed, met_mean(congestion, count),
             met_median(minutes, count), top);
    free(congestion);
    free(minutes);
    free(rows);
    return ST_OK;
}
