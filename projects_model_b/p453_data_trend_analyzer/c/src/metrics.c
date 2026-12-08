#include "common.h"

static int int64_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) { return -1; }
    if (left > right) { return 1; }
    return 0;
}

static int64_t percentile(const int64_t *values, int count, int percent) {
    if (count == 0) { return 0; }
    int64_t index = ((int64_t)percent * count + 99) / 100 - 1;
    if (index < 0) { index = 0; }
    if (index >= count) { index = count - 1; }
    return values[index];
}

bool met_analyze(const Series *series, Stats *stats) {
    if (series->npoints == 0) { return false; }
    int64_t values[MAX_POINTS];
    int count = dom_values(series, values, MAX_POINTS);
    int64_t ordered[MAX_POINTS];
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), int64_compare);
    int64_t total = 0;
    for (int index = 0; index < count; index += 1) { total += values[index]; }
    stats->valid = true;
    stats->count = (int64_t)count;
    stats->minimum = ordered[0];
    stats->maximum = ordered[count - 1];
    stats->mean = srch_signed_div(total, (int64_t)count);
    int middle = count / 2;
    if (count % 2 == 1) {
        stats->median = ordered[middle];
    } else {
        stats->median = srch_signed_div(ordered[middle - 1] + ordered[middle], 2);
    }
    stats->p25 = percentile(ordered, count, 25);
    stats->p75 = percentile(ordered, count, 75);
    stats->first_period = series->points[0].period;
    stats->first_value = series->points[0].value;
    stats->last_period = series->points[count - 1].period;
    stats->last_value = series->points[count - 1].value;
    stats->delta = stats->last_value - stats->first_value;
    return true;
}

StatusCode met_render(const Series *series, char *out, size_t cap) {
    Stats stats;
    if (!met_analyze(series, &stats)) {
        snprintf(out, cap, "%s", "ERR EMPTY");
        return ST_EMPTY;
    }
    snprintf(out, cap, "OK REPORT id=%s count=%" PRId64 " min=%" PRId64
             " max=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p25=%" PRId64 " p75=%" PRId64 " first=%" PRId64 ":%" PRId64
             " last=%" PRId64 ":%" PRId64 " delta=%" PRId64,
             series->id, stats.count, stats.minimum, stats.maximum, stats.mean,
             stats.median, stats.p25, stats.p75, stats.first_period,
             stats.first_value, stats.last_period, stats.last_value,
             stats.delta);
    return ST_OK;
}
