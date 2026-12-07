#include "app.h"

bool format_range(const Track *track, long long low, long long high, char *out, size_t cap) {
    int count = 0;
    long long total = 0;
    int lo = 0;
    int hi = 0;
    long long first = -1;
    long long last = -1;
    int *values = NULL;
    if (track->count > 0) {
        values = (int *)malloc(sizeof(int) * (size_t)track->count);
        if (values == NULL) {
            return false;
        }
    }
    int i = 0;
    while (i < track->count && track->samples[i].ms < low) {
        i += 1;
    }
    while (i < track->count && track->samples[i].ms <= high) {
        int bpm = track->samples[i].bpm;
        if (count == 0) {
            lo = bpm;
            hi = bpm;
            first = track->samples[i].ms;
        } else {
            if (bpm < lo) {
                lo = bpm;
            }
            if (bpm > hi) {
                hi = bpm;
            }
        }
        last = track->samples[i].ms;
        total += bpm;
        values[count] = bpm;
        count += 1;
        i += 1;
    }
    if (count == 0) {
        free(values);
        snprintf(out, cap, "RANGE %s 0 0 0 0 0 -1 -1", track->tid);
        return true;
    }
    int a = 0;
    while (a < count) {
        int b = a + 1;
        while (b < count) {
            if (values[b] < values[a]) {
                int tmp = values[a];
                values[a] = values[b];
                values[b] = tmp;
            }
            b += 1;
        }
        a += 1;
    }
    long long avg = total / (long long)count;
    int median = values[count / 2];
    snprintf(out, cap, "RANGE %s %d %lld %d %d %d %lld %lld",
             track->tid, count, avg, lo, hi, median, first, last);
    free(values);
    return true;
}
