#include "common.h"

static int compare_minutes(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

ReportStats met_summarize(const Registry *registry, const Route *routes, size_t count) {
    ReportStats stats;
    int64_t *minutes;
    size_t index;
    int64_t total = 0;
    memset(&stats, 0, sizeof(stats));
    stats.stations = (int64_t)registry->station_count;
    stats.routes = (int64_t)count;
    if (count == 0) return stats;
    minutes = (int64_t *)malloc(count * sizeof(int64_t));
    if (minutes == NULL) return stats;
    for (index = 0; index < count; index++) {
        minutes[index] = routes[index].minutes;
        stats.fare += routes[index].fare;
        stats.distance += routes[index].distance;
        stats.emission += routes[index].emission;
    }
    qsort(minutes, count, sizeof(int64_t), compare_minutes);
    for (index = 0; index < count; index++) total += minutes[index];
    stats.avg = total / stats.routes;
    stats.median = minutes[(count - 1) / 2];
    stats.p90 = minutes[(size_t)((90 * (int64_t)count + 99) / 100 - 1)];
    free(minutes);
    return stats;
}

void met_print_report(const ReportStats *stats) {
    printf("REPORT routes=%" PRId64 " stations=%" PRId64 " avg_min=%" PRId64
           " median_min=%" PRId64 " p90_min=%" PRId64 " total_fare=%" PRId64
           " total_distance=%" PRId64 " emission=%" PRId64 "\n",
           stats->routes, stats->stations, stats->avg, stats->median,
           stats->p90, stats->fare, stats->distance, stats->emission);
}

void met_print_filter(const Route *routes, size_t count) {
    size_t index;
    printf("FILTER count=%zu\n", count);
    for (index = 0; index < count; index++) {
        const Route *route = &routes[index];
        printf("ROUTE id=%s from=%s to=%s mode=%s minutes=%" PRId64
               " traffic=%" PRId64 " status=%s fare=%" PRId64
               " distance=%" PRId64 " emission=%" PRId64 "\n",
               route->id, route->from, route->to, route->mode, route->minutes,
               route->traffic, route->status, route->fare, route->distance,
               route->emission);
    }
}
