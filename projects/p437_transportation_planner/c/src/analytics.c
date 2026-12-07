#include "app.h"

static int compare_costs(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Stats compute_stats(const Route *routes, int count) {
    Stats result;
    long long *costs;
    int index = 0;
    memset(&result, 0, sizeof(Stats));
    result.count = (long long)count;
    if (count == 0) {
        return result;
    }
    costs = (long long *)malloc(sizeof(long long) * (size_t)count);
    if (costs == NULL) {
        return result;
    }
    while (index < count) {
        result.total_dist += routes[index].dist;
        result.total_dur += routes[index].dur;
        result.total_cost += routes[index].cost;
        costs[index] = routes[index].cost;
        index += 1;
    }
    result.mean_cost = result.total_cost / result.count;
    qsort(costs, (size_t)count, sizeof(long long), compare_costs);
    result.median_cost = costs[(count - 1) / 2];
    index = 0;
    while (index < count) {
        if (costs[index] * result.count > 2 * result.total_cost) {
            result.outliers += 1;
        }
        index += 1;
    }
    free(costs);
    return result;
}

void format_stats(const char *mode, const Stats *result, char *out, int cap) {
    snprintf(out, (size_t)cap, "OK STATS %s %lld %lld %lld %lld %lld %lld %lld",
             mode, result->count, result->total_dist, result->total_dur,
             result->total_cost, result->mean_cost, result->median_cost,
             result->outliers);
}

void stats_command(Store *state, const char *mode, char *out, int cap) {
    Route *buffer = (Route *)malloc(sizeof(Route) * MAX_ROUTES);
    Stats result;
    int count = 0;
    if (buffer == NULL) {
        snprintf(out, (size_t)cap, "ERR MEM");
        return;
    }
    count = collect_routes(state, mode, buffer, MAX_ROUTES);
    result = compute_stats(buffer, count);
    format_stats(mode, &result, out, cap);
    free(buffer);
}
