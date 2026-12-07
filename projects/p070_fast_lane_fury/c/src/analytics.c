#include "app.h"

static int compare_ints(const void *pa, const void *pb) {
    const int left = *(const int *)pa;
    const int right = *(const int *)pb;
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

int median_of(const int *ordered, int count) {
    if (count <= 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    long long sum = (long long)ordered[mid - 1] + (long long)ordered[mid];
    return (int)(sum / 2);
}

Stats compute_stats(const State *state) {
    Stats stats;
    stats.cars = state->car_count;
    stats.races = state->result_count;
    stats.has_time = false;
    stats.best = 0;
    stats.worst = 0;
    stats.mean = 0;
    stats.median = 0;
    if (stats.races == 0) {
        return stats;
    }
    int times[MAX_RESULTS];
    int i = 0;
    while (i < state->result_count) {
        times[i] = state->results[i].ms;
        i += 1;
    }
    qsort(times, (size_t)stats.races, sizeof(int), compare_ints);
    long long total = 0;
    i = 0;
    while (i < stats.races) {
        total += (long long)times[i];
        i += 1;
    }
    stats.best = times[0];
    stats.worst = times[stats.races - 1];
    stats.mean = (int)(total / (long long)stats.races);
    stats.median = median_of(times, stats.races);
    stats.has_time = true;
    return stats;
}

void format_stats(const Stats *stats, char *out, size_t out_size) {
    if (!stats->has_time) {
        snprintf(out, out_size, "STATS cars=%d races=%d best=- worst=- mean=- median=-",
                 stats->cars, stats->races);
        return;
    }
    snprintf(out, out_size,
             "STATS cars=%d races=%d best=%d worst=%d mean=%d median=%d",
             stats->cars, stats->races, stats->best, stats->worst,
             stats->mean, stats->median);
}
