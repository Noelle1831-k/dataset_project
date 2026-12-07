#include "app.h"

int count_status(const Store *store, int code) {
    int i = 0;
    int total = 0;
    while (i < store->count) {
        if (store->vehicles[i].status == code) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int total_damage(const Store *store) {
    int i = 0;
    int total = 0;
    while (i < store->count) {
        total += store->vehicles[i].damage;
        i += 1;
    }
    return total;
}

int floor_mean(const int *values, int n) {
    long long total = 0;
    int i = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        total += values[i];
        i += 1;
    }
    return (int)(total / n);
}

int lower_median(const int *values, int n) {
    int index = 0;
    if (n <= 0) {
        return 0;
    }
    index = (n - 1) / 2;
    return values[index];
}

TimeStats time_stats(const Store *store) {
    Vehicle rows[CAPACITY];
    int times[CAPACITY];
    int n = 0;
    int i = 0;
    TimeStats stats;
    memset(&stats, 0, sizeof(stats));
    n = finished_rows(store, rows, CAPACITY);
    for (i = 0; i < n; i += 1) {
        times[i] = rows[i].total_ms;
    }
    i = 1;
    while (i < n) {
        int key = times[i];
        int j = i - 1;
        while (j >= 0 && times[j] > key) {
            times[j + 1] = times[j];
            j -= 1;
        }
        times[j + 1] = key;
        i += 1;
    }
    stats.mean = floor_mean(times, n);
    stats.median = lower_median(times, n);
    stats.best = times[0];
    stats.worst = times[n - 1];
    copy_word(stats.best_vid, sizeof(stats.best_vid), rows[0].vid);
    return stats;
}

void format_stats(const Store *store, Out *out) {
    char buf[OUT_WIDTH];
    int finished = count_status(store, FINISHED);
    snprintf(buf, sizeof(buf), "STATS %d %d %d %d", store->count,
             finished, count_status(store, RETIRED), total_damage(store));
    out_line(out, buf);
    if (finished > 0) {
        TimeStats stats = time_stats(store);
        snprintf(buf, sizeof(buf), "TIMES %d %d %d %d",
                 stats.mean, stats.median, stats.best, stats.worst);
        out_line(out, buf);
        snprintf(buf, sizeof(buf), "BEST %s", stats.best_vid);
        out_line(out, buf);
    }
}

int do_stats(Store *store, const Tokens *tokens, Out *out) {
    out_reset(out);
    if (!parse_count(tokens, 1, 1)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    format_stats(store, out);
    return 0;
}

void summary(const Store *store, char *buf, size_t cap) {
    snprintf(buf, cap, "GARAGE %d %d", store->count, total_damage(store));
}
