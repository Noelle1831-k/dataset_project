#include "common.h"

static int met_compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_compute(const Registry *registry, Stats *stats) {
    int64_t values[DOM_MAX_LAYERS];
    Totals totals = reg_totals(registry);
    int count = registry->count;
    int index = 0;
    int64_t middle = 0;
    memset(stats, 0, sizeof(*stats));
    stats->layers = count;
    stats->strokes = totals.strokes;
    stats->erases = totals.erases;
    stats->coverage = totals.coverage;
    if (count == 0) return;
    for (index = 0; index < count; index += 1) values[index] = registry->layers[index].coverage;
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_values);
    middle = count / 2;
    stats->median = count % 2 == 0 ? (values[middle - 1] + values[middle]) / 2 : values[middle];
    stats->mean = totals.coverage / count;
    stats->maximum = values[count - 1];
}

void met_render(const Registry *registry, int64_t top_count, FILE *stream) {
    Stats stats;
    Layer ranked[DOM_MAX_LAYERS];
    int count = 0;
    int index = 0;
    met_compute(registry, &stats);
    fprintf(stream, "STATS layers=%" PRId64 " strokes=%" PRId64 " erases=%" PRId64
            " coverage=%" PRId64 " mean=%" PRId64 " median=%" PRId64 " max=%" PRId64 "\n",
            stats.layers, stats.strokes, stats.erases, stats.coverage, stats.mean,
            stats.median, stats.maximum);
    srch_leaderboard((Registry *)registry, top_count, ranked, DOM_MAX_LAYERS, &count);
    for (index = 0; index < count; index += 1) {
        fprintf(stream, "TOP %d id=%s coverage=%" PRId64 " z=%" PRId64 "\n", index + 1,
                ranked[index].id, ranked[index].coverage, ranked[index].z);
    }
}
