#include "app.h"

static int int_cmp(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long median_of(int *values, int n)
{
    int mid;
    if (n <= 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), int_cmp);
    mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return ((long long)values[mid - 1] + (long long)values[mid]) / 2;
}

int stats_line(const Store *st, char *out, int cap)
{
    long long total = 0;
    long long hits = 0;
    int lo = -1;
    int hi = -1;
    int pitches[MAX_EVENTS];
    int durs[MAX_EVENTS];
    int npitch = 0;
    int i;
    int j;
    int used;
    long long mean = 0;
    for (i = 0; i < st->count; i += 1) {
        const Note *ev = &st->events[i];
        int seen = 0;
        total += ev->dur;
        durs[i] = ev->dur;
        for (j = 0; j < npitch; j += 1) {
            if (pitches[j] == ev->pitch) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            pitches[npitch] = ev->pitch;
            npitch += 1;
        }
        if (lo < 0 || ev->pitch < lo) {
            lo = ev->pitch;
        }
        if (ev->pitch > hi) {
            hi = ev->pitch;
        }
        if (in_scale(st, ev->pitch)) {
            hits += 1;
        }
    }
    if (st->count > 0) {
        mean = total / st->count;
    }
    used = sb_add(out, cap, 0, "STATS cnt=%d total=%lld mean=%lld med=%lld lo=%d hi=%d dist=%d hits=%lld",
                  st->count, total, mean, median_of(durs, st->count), lo, hi, npitch, hits);
    return used;
}
