#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static int64_t met_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, count * sizeof(int64_t));
    qsort(ordered, count, sizeof(int64_t), met_compare);
    size_t middle = count / 2;
    int64_t result;
    if (count % 2 == 1) {
        result = ordered[middle];
    } else {
        result = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    free(ordered);
    return result;
}

static int64_t met_p90(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t *ordered = malloc(count * sizeof(int64_t));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, count * sizeof(int64_t));
    qsort(ordered, count, sizeof(int64_t), met_compare);
    int64_t index = (9 * (int64_t)count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    int64_t result = ordered[(size_t)index];
    free(ordered);
    return result;
}

void met_compute(const Archive *items, size_t count, Metrics *metrics) {
    memset(metrics, 0, sizeof(Metrics));
    metrics->count = (int64_t)count;
    if (count > 0) {
        int64_t *sizes = malloc(count * sizeof(int64_t));
        if (sizes == NULL) {
            return;
        }
        for (size_t i = 0; i < count; i++) {
            sizes[i] = items[i].size;
            metrics->total += items[i].size;
            metrics->units += dom_effective(&items[i]);
            if (strcmp(items[i].mode, "FULL") == 0) {
                metrics->full += 1;
            }
        }
        metrics->mean = metrics->total / metrics->count;
        metrics->median = met_median(sizes, count);
        metrics->p90 = met_p90(sizes, count);
        metrics->max = sizes[0];
        metrics->min = sizes[0];
        for (size_t i = 1; i < count; i++) {
            if (sizes[i] > metrics->max) {
                metrics->max = sizes[i];
            }
            if (sizes[i] < metrics->min) {
                metrics->min = sizes[i];
            }
        }
        if (metrics->median > 0) {
            for (size_t i = 0; i < count; i++) {
                if (sizes[i] > 2 * metrics->median) {
                    metrics->outliers += 1;
                }
            }
        }
        free(sizes);
    }
    metrics->incr = metrics->count - metrics->full;
}

void met_render_report(const Metrics *metrics, char out[], size_t cap) {
    snprintf(out, cap,
             "REPORT %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
             " %" PRId64,
             metrics->count, metrics->total, metrics->units, metrics->mean,
             metrics->median, metrics->p90, metrics->max, metrics->min,
             metrics->outliers, metrics->full, metrics->incr);
}

void met_print_filter(Archive *rows, size_t count) {
    printf("FILTER %zu\n", count);
    for (size_t i = 0; i < count; i++) {
        printf("ROW %s %s %s %" PRId64 " %" PRId64 "\n",
               rows[i].ident, rows[i].target, rows[i].mode,
               rows[i].size, rows[i].ratio);
    }
}
