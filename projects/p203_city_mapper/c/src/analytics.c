#include "app.h"

static long long duration_scratch[CAPACITY];

void analytics_mode_line(const Store *store, int mode, char *out, size_t cap) {
    long long count = 0;
    long long sum_dist = 0;
    long long sum_dur = 0;
    for (int i = 0; i < store->size; i += 1) {
        const Leg *leg = &store->legs[i];
        if (leg->mode != mode) {
            continue;
        }
        duration_scratch[count] = leg->dur;
        count += 1;
        sum_dist += leg->dist;
        sum_dur += leg->dur;
    }
    long long mean_dur = count > 0 ? sum_dur / count : 0;
    for (long long i = 1; i < count; i += 1) {
        long long current = duration_scratch[i];
        long long j = i - 1;
        while (j >= 0 && duration_scratch[j] > current) {
            duration_scratch[j + 1] = duration_scratch[j];
            j -= 1;
        }
        duration_scratch[j + 1] = current;
    }
    long long median_dur = count > 0 ? duration_scratch[count / 2] : 0;
    snprintf(out, cap, "S %s %lld %lld %lld %lld %lld", mode_name(mode), count, sum_dist, sum_dur, mean_dur, median_dur);
}

void analytics_total_line(const Store *store, char *out, size_t cap) {
    long long count = 0;
    long long sum_dist = 0;
    long long sum_dur = 0;
    for (int i = 0; i < store->size; i += 1) {
        count += 1;
        sum_dist += store->legs[i].dist;
        sum_dur += store->legs[i].dur;
    }
    snprintf(out, cap, "TOTAL %lld %lld %lld", count, sum_dist, sum_dur);
}
