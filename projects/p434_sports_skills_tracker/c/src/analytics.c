#include "app.h"

static int points_compare(const void *lhs, const void *rhs) {
    long long left = *(const long long *)lhs;
    long long right = *(const long long *)rhs;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static long long median_points(Store *store) {
    long long values[MAX_SKILLS];
    int n = store->count;
    int i;
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        values[i] = store->skills[i].total_points;
    }
    qsort(values, (size_t)n, sizeof(long long), points_compare);
    return values[(n - 1) / 2];
}

void analytics_stats(Store *store) {
    int n = store->count;
    int active = 0;
    int i;
    long long points = 0;
    long long reps = 0;
    long long avg = 0;
    long long median;
    char top[ID_BUF];
    for (i = 0; i < n; i++) {
        if (store->skills[i].status == 0) {
            active += 1;
        }
        points += store->skills[i].total_points;
        reps += store->skills[i].total_reps;
    }
    if (n > 0) {
        avg = points / n;
    }
    median = median_points(store);
    ranking_best_id(store, top, ID_BUF);
    printf("STATS n=%d active=%d points=%lld reps=%lld avg=%lld median=%lld top=%s\n", n,
           active, points, reps, avg, median, top);
}
