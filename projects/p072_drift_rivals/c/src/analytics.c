#include "app.h"

/* Aggregate statistics with integer mean/median and report formatting. */

long long median_of(long long *values, int n) {
    int i;
    int j;
    if (n <= 0) {
        return 0;
    }
    for (i = 1; i < n; i += 1) {
        long long key = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return tdiv(values[n / 2 - 1] + values[n / 2], 2);
}

void build_stats(const World *w, Stats *out) {
    long long values[MAX_CARS];
    int cars = 0;
    int ids[MAX_CARS];
    int total_ids = world_ids(w, ids);
    int i;
    long long total = 0;
    long long peak = 0;
    for (i = 0; i < total_ids; i += 1) {
        const Car *car = world_find_const(w, ids[i]);
        if (car != NULL) {
            values[cars] = car->best;
            cars += 1;
        }
    }
    for (i = 0; i < cars; i += 1) {
        total += values[i];
        if (values[i] > peak) {
            peak = values[i];
        }
    }
    out->cars = cars;
    out->runs = w->runs;
    out->total = total;
    out->peak = peak;
    out->mean = cars > 0 ? tdiv(total, cars) : 0;
    out->median = median_of(values, cars);
    out->damaged = world_damaged(w);
}

void stats_line(const Stats *s, char *buf, size_t cap) {
    snprintf(buf, cap,
             "STATS cars=%d runs=%lld total=%lld mean=%lld median=%lld "
             "max=%lld damaged=%d",
             s->cars, s->runs, s->total, s->mean, s->median, s->peak,
             s->damaged);
}
