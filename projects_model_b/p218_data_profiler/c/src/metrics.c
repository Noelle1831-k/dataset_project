#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

static int64_t trunc_ratio(int64_t numerator, int64_t denominator) {
    if (denominator == 0) {
        return 0;
    }
    int64_t magnitude = (int64_t)(llabs(numerator) / denominator);
    return numerator < 0 ? -magnitude : magnitude;
}

StatusCode met_summarize(const Dataset *dataset, int64_t band, MetricStats *stats) {
    int present_count = dom_present_count(dataset);
    int64_t *values = NULL;
    if (present_count > 0) {
        values = (int64_t *)malloc((size_t)present_count * sizeof(int64_t));
        if (values == NULL) {
            return ST_LIMIT;
        }
        dom_present_values(dataset, values);
    }
    memset(stats, 0, sizeof(*stats));
    stats->count = dataset->count;
    stats->present = present_count;
    stats->missing = stats->count - stats->present;
    stats->missing_bp = stats->count == 0 ? 0 : (stats->missing * 10000) / stats->count;
    int64_t total = 0;
    for (int index = 0; index < present_count; ++index) {
        total += values[index];
    }
    stats->mean_x100 = trunc_ratio(total * 100, stats->present);
    if (present_count > 0) {
        qsort(values, (size_t)present_count, sizeof(int64_t), compare_i64);
        stats->minimum = values[0];
        stats->maximum = values[present_count - 1];
        if (present_count % 2 == 1) {
            stats->median_x100 = values[present_count / 2] * 100;
        } else {
            stats->median_x100 =
                (values[present_count / 2 - 1] + values[present_count / 2]) * 50;
        }
    }
    stats->range = stats->maximum - stats->minimum;
    for (int index = 0; index < present_count; ++index) {
        int64_t difference = values[index] * 100 - stats->mean_x100;
        if (llabs(difference) > band * 100) {
            stats->outliers += 1;
        }
    }
    free(values);
    return ST_OK;
}

int64_t met_metric_value(const MetricStats *stats, const char *metric) {
    if (strcmp(metric, "mean") == 0) {
        return stats->mean_x100;
    }
    if (strcmp(metric, "median") == 0) {
        return stats->median_x100;
    }
    if (strcmp(metric, "missing") == 0) {
        return stats->missing_bp;
    }
    if (strcmp(metric, "range") == 0) {
        return stats->range;
    }
    if (strcmp(metric, "outliers") == 0) {
        return stats->outliers;
    }
    return 0;
}

StatusCode met_profile_line(const Dataset *dataset, int64_t band, char *out, size_t capacity) {
    MetricStats stats;
    StatusCode status = met_summarize(dataset, band, &stats);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity,
        "OK PROFILE id=%s count=%" PRId64 " present=%" PRId64 " missing=%" PRId64
        " missing_bp=%" PRId64 " mean_x100=%" PRId64 " median_x100=%" PRId64
        " min=%" PRId64 " max=%" PRId64 " range=%" PRId64 " outliers=%" PRId64,
        dataset->ident, stats.count, stats.present, stats.missing, stats.missing_bp,
        stats.mean_x100, stats.median_x100, stats.minimum, stats.maximum,
        stats.range, stats.outliers);
    return ST_OK;
}
