#include "common.h"

void resp_clear(Response *response) {
    response->status = ST_OK;
    response->stop = false;
    response->count = 0;
}

void resp_addf(Response *response, const char *format, ...) {
    va_list arguments;
    if (response->count >= RESP_MAX_LINES) {
        return;
    }
    va_start(arguments, format);
    vsnprintf(response->lines[response->count], RESP_LINE, format, arguments);
    va_end(arguments);
    response->count++;
}

static int compare_i64(const void *left_value, const void *right_value) {
    int64_t left = *(const int64_t *)left_value;
    int64_t right = *(const int64_t *)right_value;
    return left < right ? -1 : left > right;
}

void met_percentile(const int64_t *sorted_values, int count, int basis, int64_t *output) {
    if (count <= 0) {
        *output = 0;
        return;
    }
    *output = sorted_values[((int64_t)(count - 1) * basis) / 100];
}

Metrics met_compute(const Driver *drivers, int count) {
    Metrics metrics;
    int64_t scores[REG_MAX];
    int64_t total = 0;
    memset(&metrics, 0, sizeof(metrics));
    metrics.drivers = count;
    for (int index = 0; index < count; index++) {
        scores[index] = drivers[index].best;
        metrics.runs += drivers[index].runs;
    }
    if (count == 0) {
        return metrics;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_i64);
    for (int index = 0; index < count; index++) {
        total += scores[index];
    }
    if (count % 2 == 1) {
        metrics.median = scores[count / 2];
    } else {
        metrics.median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    }
    metrics.mean = total / metrics.drivers;
    met_percentile(scores, count, 90, &metrics.p90);
    metrics.max = scores[count - 1];
    return metrics;
}

void met_format_item(const Driver *driver, char *output, size_t capacity) {
    snprintf(output, capacity, "ITEM %s %" PRId64 " %s", driver->id, driver->best,
             driver->car);
}

void met_format_rank(int position, const Driver *driver, char *output, size_t capacity) {
    snprintf(output, capacity, "RANK %d %s %" PRId64 " %s", position, driver->id,
             driver->best, driver->car);
}

void met_format_stats(const Metrics *metrics, char *output, size_t capacity) {
    snprintf(output, capacity,
             "OK STATS drivers=%" PRId64 " runs=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64,
             metrics->drivers, metrics->runs, metrics->mean, metrics->median,
             metrics->p90, metrics->max);
}
