#include "common.h"

static int cmp_value(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

static int64_t nearest_rank(const int64_t *values, size_t n, int64_t percentile) {
    if (n == 0) return 0;
    int64_t rank = (percentile * (int64_t)n + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > (int64_t)n) rank = (int64_t)n;
    return values[(size_t)(rank - 1)];
}

void met_compute(const Element *items, size_t n, Stats *stats) {
    stats->count = (int64_t)n;
    stats->total_weight = 0;
    stats->mean = 0;
    stats->median = 0;
    stats->p90 = 0;
    stats->p95 = 0;
    stats->maximum = 0;
    stats->minimum = 0;
    stats->spread = 0;
    stats->outliers = 0;
    if (n == 0) return;
    int64_t values[MAX_ELEMENTS];
    for (size_t index = 0; index < n; index++) {
        values[index] = items[index].weight;
        stats->total_weight += items[index].weight;
    }
    qsort(values, n, sizeof(int64_t), cmp_value);
    stats->mean = stats->total_weight / (int64_t)n;
    const size_t middle = n / 2;
    if (n % 2 == 1) {
        stats->median = values[middle];
    } else {
        stats->median = (values[middle - 1] + values[middle]) / 2;
    }
    stats->p90 = nearest_rank(values, n, 90);
    stats->p95 = nearest_rank(values, n, 95);
    stats->maximum = values[n - 1];
    stats->minimum = values[0];
    stats->spread = stats->maximum - stats->minimum;
    for (size_t index = 0; index < n; index++) {
        int64_t difference = values[index] - stats->mean;
        if (difference < 0) difference = -difference;
        if (difference > 200) stats->outliers++;
    }
}

void met_render_stats(const Stats *stats) {
    printf("COUNT %" PRId64 "\n", stats->count);
    printf("TOTAL_WEIGHT %" PRId64 "\n", stats->total_weight);
    printf("MEAN %" PRId64 "\n", stats->mean);
    printf("MEDIAN %" PRId64 "\n", stats->median);
    printf("P90 %" PRId64 "\n", stats->p90);
    printf("P95 %" PRId64 "\n", stats->p95);
    printf("MAX %" PRId64 "\n", stats->maximum);
    printf("MIN %" PRId64 "\n", stats->minimum);
    printf("SPREAD %" PRId64 "\n", stats->spread);
    printf("OUTLIERS %" PRId64 "\n", stats->outliers);
}

void met_render_elements(const Element *items, size_t n) {
    if (n == 0) {
        printf("EMPTY\n");
        return;
    }
    for (size_t index = 0; index < n; index++) {
        printf("%s %s %s %d %s\n", items[index].id, items[index].kind,
               items[index].tag, items[index].weight, items[index].name);
    }
}

void met_render_ranked(const Element *items, size_t n) {
    if (n == 0) {
        printf("EMPTY\n");
        return;
    }
    for (size_t index = 0; index < n; index++) {
        printf("%zu %s %d %s\n", index + 1, items[index].id,
               items[index].weight, items[index].name);
    }
}
