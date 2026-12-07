#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

Stats met_evaluate(const Route *routes, size_t count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = (int64_t)count;
    if (count == 0) {
        return stats;
    }
    int64_t *minutes = malloc(count * sizeof(int64_t));
    if (minutes == NULL) {
        stats.count = 0;
        return stats;
    }
    for (size_t index = 0; index < count; ++index) {
        stats.total_minutes += routes[index].minutes;
        stats.total_km += routes[index].km;
        stats.total_cost += routes[index].cost;
        minutes[index] = routes[index].minutes;
    }
    qsort(minutes, count, sizeof(int64_t), compare_i64);
    stats.mean_minutes = stats.total_minutes / stats.count;
    if (stats.count % 2 == 1) {
        stats.median_minutes = minutes[count / 2];
    } else {
        int64_t left = minutes[count / 2 - 1];
        int64_t right = minutes[count / 2];
        stats.median_minutes = (left + right) / 2;
    }
    int64_t rank = (9 * stats.count + 9) / 10 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= stats.count) {
        rank = stats.count - 1;
    }
    stats.p90_minutes = minutes[rank];
    stats.min_minutes = minutes[0];
    stats.max_minutes = minutes[count - 1];
    free(minutes);
    return stats;
}

void met_print_route(const char *prefix, const Route *route) {
    printf("%s id=%s from=%s to=%s mode=%s minutes=%" PRId64
           " km=%" PRId64 " cost=%" PRId64 " safety=%" PRId64 "\n",
           prefix, route->id, route->src, route->dst, route->mode,
           route->minutes, route->km, route->cost, route->safety);
}

void met_print_stats(const Route *routes, size_t count) {
    Stats stats = met_evaluate(routes, count);
    printf("STATS count=%" PRId64 " total_minutes=%" PRId64
           " total_km=%" PRId64 " total_cost=%" PRId64
           " mean_minutes=%" PRId64 " median_minutes=%" PRId64
           " p90_minutes=%" PRId64 " min_minutes=%" PRId64
           " max_minutes=%" PRId64 "\n",
           stats.count, stats.total_minutes, stats.total_km,
           stats.total_cost, stats.mean_minutes, stats.median_minutes,
           stats.p90_minutes, stats.min_minutes, stats.max_minutes);
}

void met_print_plan(const char *src, const char *dst, const Route *legs,
                    size_t count) {
    Stats stats = met_evaluate(legs, count);
    printf("OK PLAN from=%s to=%s minutes=%" PRId64 " km=%" PRId64
           " cost=%" PRId64 " hops=%zu\n",
           src, dst, stats.total_minutes, stats.total_km, stats.total_cost,
           count);
    for (size_t index = 0; index < count; ++index) {
        const Route *route = &legs[index];
        printf("LEG %zu id=%s from=%s to=%s mode=%s minutes=%" PRId64
               " km=%" PRId64 " cost=%" PRId64 " safety=%" PRId64 "\n",
               index + 1, route->id, route->src, route->dst, route->mode,
               route->minutes, route->km, route->cost, route->safety);
    }
    met_print_stats(legs, count);
}
