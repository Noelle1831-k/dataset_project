#include "app.h"

static long long deviation_total_values(const int *values, int count, long long base) {
    long long total = 0;
    int i = 0;
    while (i < count) {
        long long diff = values[i] - base;
        if (diff < 0) {
            diff = -diff;
        }
        total += diff;
        i += 1;
    }
    return total;
}

static long long peak_sample_ms(const Track *track) {
    if (track->count == 0) {
        return -1;
    }
    long long best_ms = track->samples[0].ms;
    int best_bpm = track->samples[0].bpm;
    int i = 1;
    while (i < track->count) {
        if (track->samples[i].bpm > best_bpm) {
            best_bpm = track->samples[i].bpm;
            best_ms = track->samples[i].ms;
        }
        i += 1;
    }
    return best_ms;
}

void compute_stats(const Track *track, Stats *stats) {
    memset(stats, 0, sizeof(Stats));
    stats->n = track->count;
    stats->base = track->base;
    if (track->count == 0) {
        stats->peak_ms = -1;
        return;
    }
    int *values = (int *)malloc(sizeof(int) * (size_t)track->count);
    if (values == NULL) {
        stats->peak_ms = -1;
        return;
    }
    long long total = 0;
    int i = 0;
    while (i < track->count) {
        values[i] = track->samples[i].bpm;
        total += values[i];
        i += 1;
    }
    int a = 0;
    while (a < track->count) {
        int b = a + 1;
        while (b < track->count) {
            if (values[b] < values[a]) {
                int tmp = values[a];
                values[a] = values[b];
                values[b] = tmp;
            }
            b += 1;
        }
        a += 1;
    }
    stats->lo = values[0];
    stats->hi = values[track->count - 1];
    stats->avg = total / stats->n;
    stats->median = values[track->count / 2];
    stats->spread = stats->hi - stats->lo;
    long long delta = 0;
    i = 1;
    while (i < track->count) {
        long long diff = track->samples[i].bpm - track->samples[i - 1].bpm;
        if (diff < 0) {
            diff = -diff;
        }
        delta += diff;
        i += 1;
    }
    stats->delta = delta;
    stats->dev = deviation_total_values(values, track->count, track->base);
    stats->peak_ms = peak_sample_ms(track);
    free(values);
}

bool format_stats(const Track *track, char *out, size_t cap) {
    Stats stats;
    compute_stats(track, &stats);
    snprintf(out, cap, "STATS %s %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",
             track->tid, stats.n, stats.base, stats.lo, stats.hi, stats.avg,
             stats.median, stats.spread, stats.delta, stats.dev, stats.peak_ms);
    return true;
}
