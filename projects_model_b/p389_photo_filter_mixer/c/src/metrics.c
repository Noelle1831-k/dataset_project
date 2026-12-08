#include "common.h"

MixMetrics met_summarize(const int64_t *values, int count) {
    MixMetrics metrics = {0, 0, 0, 0, 0};
    if (count <= 0) {
        return metrics;
    }
    int64_t ordered[FILTER_MAX];
    for (int i = 0; i < count; ++i) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < count; ++i) {
        int64_t key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            --j;
        }
        ordered[j + 1] = key;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += ordered[i];
    }
    metrics.count = count;
    metrics.mean = total / count;
    int middle = count / 2;
    metrics.median = ordered[middle];
    if (count % 2 == 0) {
        metrics.median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    metrics.maximum = ordered[count - 1];
    metrics.spread = metrics.maximum - ordered[0];
    return metrics;
}

void met_print_mix(const int64_t *values, int count) {
    MixMetrics metrics = met_summarize(values, count);
    printf("MIX count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
           " max=%" PRId64 " spread=%" PRId64 "\n",
           metrics.count, metrics.mean, metrics.median,
           metrics.maximum, metrics.spread);
}

void met_print_search_header(int count, const int64_t *values) {
    MixMetrics metrics = met_summarize(values, count);
    printf("SEARCH count=%d mean=%" PRId64 " median=%" PRId64
           " max=%" PRId64 "\n",
           count, metrics.mean, metrics.median, metrics.maximum);
}

void met_print_filter(const Filter *preset, int64_t uses) {
    printf("FILTER id=%s category=%s strength=%" PRId64
           " delta=%" PRId64 ",%" PRId64 ",%" PRId64 " uses=%" PRId64 "\n",
           preset->filter_id, preset->category, preset->strength_bp,
           preset->r_shift, preset->g_shift, preset->b_shift, uses);
}
