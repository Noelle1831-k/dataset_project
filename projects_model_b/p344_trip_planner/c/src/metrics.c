#include "common.h"

void met_render_route(const Route *route, char *buffer, size_t size) {
    snprintf(buffer, size,
             "ROUTE id=%s from=%s to=%s km=%" PRId64 " min=%" PRId64
             " cost=%" PRId64 " mode=%s xfers=%" PRId64 " score=%" PRId64,
             route->id, route->origin, route->destination, route->distance,
             route->duration, route->cost, route->mode, route->transfers,
             dom_score(route));
}

void met_render_plan(int rank, const Route *route, char *buffer, size_t size) {
    snprintf(buffer, size,
             "PLAN %d id=%s score=%" PRId64 " min=%" PRId64
             " cost=%" PRId64 " mode=%s",
             rank, route->id, dom_score(route), route->duration,
             route->cost, route->mode);
}

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(int64_t *values, size_t count) {
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), met_compare_i64);
    size_t mid = count / 2;
    if (count % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

void met_report(const Registry *registry) {
    size_t count = reg_count(registry);
    if (count == 0) {
        printf("REPORT count=0 avg_cost=0 avg_min=0 median_min=0 max_km=0 best=NONE\n");
        return;
    }
    size_t best = 0;
    for (size_t i = 1; i < count; ++i) {
        int64_t score = dom_score(&registry->items[i]);
        int64_t current = dom_score(&registry->items[best]);
        if (score > current ||
            (score == current && strcmp(registry->items[i].id, registry->items[best].id) < 0)) {
            best = i;
        }
    }
    int64_t *durations = malloc(count * sizeof(int64_t));
    if (durations == NULL) return;
    for (size_t i = 0; i < count; ++i) durations[i] = registry->items[i].duration;
    printf("REPORT count=%zu avg_cost=%" PRId64 " avg_min=%" PRId64
           " median_min=%" PRId64 " max_km=%" PRId64 " best=%s\n",
           count, reg_total_cost(registry) / (int64_t)count,
           reg_total_duration(registry) / (int64_t)count,
           met_median(durations, count), reg_max_distance(registry),
           registry->items[best].id);
    free(durations);
}
