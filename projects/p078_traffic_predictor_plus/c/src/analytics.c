#include "app.h"

static int compare_ints(const void *a, const void *b) {
    int left = *(const int *)a;
    int right = *(const int *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int collect_scores(const Store *s, int hour, int *scores) {
    Segment *all[MAX_SEGMENTS];
    int total = store_all(s, all);
    int i = 0;
    while (i < total) {
        scores[i] = predict_score(all[i], hour);
        i += 1;
    }
    return total;
}

static int integer_mean(const int *values, int count) {
    long long total = 0;
    int i = 0;
    while (i < count) {
        total += values[i];
        i += 1;
    }
    if (count <= 0) {
        return 0;
    }
    return (int)(total / (long long)count);
}

static int integer_peak(const int *values, int count) {
    int peak = 0;
    int i = 0;
    while (i < count) {
        if (values[i] > peak) {
            peak = values[i];
        }
        i += 1;
    }
    return peak;
}

static int integer_median(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    int lower = values[count / 2 - 1];
    int upper = values[count / 2];
    return (lower + upper) / 2;
}

void format_stats(const Store *s, int hour, char *out, size_t out_size) {
    int scores[MAX_SEGMENTS];
    int count = collect_scores(s, hour, scores);
    int mean = integer_mean(scores, count);
    int peak = integer_peak(scores, count);
    int median = integer_median(scores, count);
    snprintf(out, out_size, "STATS %d %d %d %d %d %d", s->count, s->obs_total,
             s->inc_total, mean, peak, median);
}
