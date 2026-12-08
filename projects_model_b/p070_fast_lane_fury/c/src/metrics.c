#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    return first > second ? 1 : 0;
}

void met_calculate(const Racer *items, int count, MetricsSummary *summary) {
    memset(summary, 0, sizeof(*summary));
    snprintf(summary->top, sizeof(summary->top), "none");
    summary->count = count;
    if (count <= 0) {
        return;
    }
    int64_t *values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) {
        return;
    }
    int64_t total = 0;
    const Racer *leader = &items[0];
    for (int index = 0; index < count; ++index) {
        values[index] = items[index].points;
        total += values[index];
        if (items[index].points > leader->points ||
            (items[index].points == leader->points && strcmp(items[index].id, leader->id) < 0)) {
            leader = &items[index];
        }
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    summary->mean_x10 = total * 10 / count;
    summary->median = values[(count - 1) / 2];
    int64_t p90_index = ((9 * summary->count + 9) / 10) - 1;
    if (p90_index < 0) {
        p90_index = 0;
    }
    if (p90_index > summary->count - 1) {
        p90_index = summary->count - 1;
    }
    summary->p90 = values[p90_index];
    for (int index = 0; index < count; ++index) {
        if (values[index] * summary->count > 2 * total) {
            summary->outliers += 1;
        }
    }
    snprintf(summary->top, sizeof(summary->top), "%s", leader->id);
    free(values);
}

void met_print_row(const Racer *racer) {
    printf("ROW id=%s car=%s speed=%" PRId64 " grip=%" PRId64 " runs=%" PRId64
           " points=%" PRId64 " best=%" PRId64 " status=%s\n",
           racer->id, racer->car, racer->speed, racer->grip, racer->runs,
           racer->points, racer->best, dom_class_name(dom_classify(racer->points)));
}

void met_print_report(const MetricsSummary *summary, int64_t total_runs, int64_t total_points) {
    printf("RACERS %" PRId64 "\n", summary->count);
    printf("RUNS %" PRId64 "\n", total_runs);
    printf("POINTS %" PRId64 "\n", total_points);
    printf("MEAN_X10 %" PRId64 "\n", summary->mean_x10);
    printf("MEDIAN %" PRId64 "\n", summary->median);
    printf("P90 %" PRId64 "\n", summary->p90);
    printf("OUTLIERS %" PRId64 "\n", summary->outliers);
    printf("TOP %s\n", summary->top);
    printf("END\n");
}
