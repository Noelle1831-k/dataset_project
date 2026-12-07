#include "app.h"

static int compare_minutes(const void *left, const void *right) {
    const long long *a = (const long long *)left;
    const long long *b = (const long long *)right;
    if (*a < *b) {
        return -1;
    }
    if (*a > *b) {
        return 1;
    }
    return 0;
}

void stats_report(const Store *store) {
    if (store->count == 0) {
        puts("STATS 0 0 0 0 0 0");
        return;
    }
    long long total_distance = 0;
    long long total_minutes = 0;
    long long total_cost = 0;
    long long max_traffic = 0;
    long long minutes[MAX_ROUTES];
    for (int i = 0; i < store->count; i += 1) {
        total_distance += store->routes[i].distance;
        total_minutes += store->routes[i].minutes;
        total_cost += store->routes[i].cost;
        if (store->routes[i].traffic > max_traffic) {
            max_traffic = store->routes[i].traffic;
        }
        minutes[i] = store->routes[i].minutes;
    }
    long long mean = total_minutes / (long long)store->count;
    qsort(minutes, (size_t)store->count, sizeof(long long), compare_minutes);
    int median_index = (store->count - 1) / 2;
    printf("STATS %d %lld %lld %lld %lld %lld\n", store->count,
           total_distance, mean, minutes[median_index], total_cost,
           max_traffic);
}
