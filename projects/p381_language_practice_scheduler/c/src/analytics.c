#include "app.h"

int analytics_median(const int *values, int n) {
    if (n == 0) {
        return 0;
    }
    int ordered[MAX_SESSIONS];
    for (int i = 0; i < n; ++i) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < n; ++i) {
        int key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
    }
    return ordered[(n - 1) / 2];
}

int analytics_pct(int target, int logged) {
    if (target <= 0) {
        return 0;
    }
    return (logged * 100) / target;
}

int analytics_avg_priority(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

void analytics_stats(const Store *store, char *out, size_t cap) {
    int count = store_count(store);
    int target = store_target_total(store);
    int logged = store_logged_total(store);
    int pct = analytics_pct(target, logged);
    int avg = analytics_avg_priority(store_priority_total(store), count);
    int minutes[MAX_SESSIONS];
    int n = store_histogram(store, minutes);
    int median = analytics_median(minutes, n);
    snprintf(out, cap, "STATS %d %d %d %d %d %d", count, target, logged, pct, avg, median);
}
