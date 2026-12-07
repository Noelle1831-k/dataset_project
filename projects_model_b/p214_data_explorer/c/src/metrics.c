#include "common.h"

static int met_int_compare(const void *left, const void *right) {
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

int64_t met_median_sorted(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return lex_trunc_div(values[middle - 1] + values[middle], 2);
}

int64_t met_percentile_sorted(const int64_t *values, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    int index = (percent * (count - 1)) / 100;
    return values[index];
}

void met_summarize(const Dataset *dataset, Stats *stats) {
    int64_t values[MAX_ROWS];
    int64_t deviations[MAX_ROWS];
    memset(stats, 0, sizeof(*stats));
    int count = dataset->count;
    stats->rows = count;
    if (count == 0) {
        return;
    }
    for (int i = 0; i < count; i += 1) {
        values[i] = dataset->rows[i].value;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_int_compare);
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    stats->sum = total;
    stats->mean = lex_trunc_div(total, count);
    stats->median = met_median_sorted(values, count);
    stats->p25 = met_percentile_sorted(values, count, 25);
    stats->p75 = met_percentile_sorted(values, count, 75);
    stats->min_value = values[0];
    stats->max_value = values[count - 1];
    for (int i = 0; i < count; i += 1) {
        int64_t delta = values[i] - stats->median;
        deviations[i] = delta < 0 ? -delta : delta;
    }
    qsort(deviations, (size_t)count, sizeof(int64_t), met_int_compare);
    int64_t mad = met_median_sorted(deviations, count);
    for (int i = 0; i < count; i += 1) {
        int64_t delta = values[i] - stats->median;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > 2 * mad) {
            stats->outliers += 1;
        }
    }
}

void met_print_report(const char *dataset_id, const Stats *stats) {
    printf("REPORT %s rows=%d sum=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " p25=%" PRId64 " p75=%" PRId64
           " min=%" PRId64 " max=%" PRId64 " outliers=%" PRId64 "\n",
           dataset_id, stats->rows, stats->sum, stats->mean, stats->median,
           stats->p25, stats->p75, stats->min_value, stats->max_value,
           stats->outliers);
}

void met_print_filter(const Observation *matches, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += matches[i].value;
    }
    printf("FILTER %d %" PRId64 "\n", count, total);
    for (int i = 0; i < count; i += 1) {
        printf("%s %" PRId64 " %s\n", matches[i].key, matches[i].value, matches[i].tag);
    }
}
