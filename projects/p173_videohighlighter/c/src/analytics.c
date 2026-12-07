#include "app.h"

static int cmp_int_asc(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int interval_pairs(const Clip *clips, int n) {
    int pairs = 0;
    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n) {
            const Clip *a = &clips[i];
            const Clip *b = &clips[j];
            if (a->start < b->end && b->start < a->end) {
                pairs += 1;
            }
            j += 1;
        }
        i += 1;
    }
    return pairs;
}

int median_score(int *scores, int n) {
    if (n == 0) {
        return -1;
    }
    qsort(scores, (size_t)n, sizeof(int), cmp_int_asc);
    if (n % 2 == 1) {
        return scores[n / 2];
    }
    int lo = scores[n / 2 - 1];
    int hi = scores[n / 2];
    return (lo + hi) / 2;
}

void cmd_stats(const Store *store, char **tokens, int ntok, Out *out) {
    if (tokens == NULL) {
        out_add(out, "ERR CMD");
        return;
    }
    Clip clips[STORE_CAPACITY];
    int scores[STORE_CAPACITY];
    int n = 0;
    int total = 0;
    int score_sum = 0;
    int lo = -1;
    int hi = -1;
    int i = 0;
    if (ntok != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    while (i < store->count) {
        clips[n] = store->clips[i];
        scores[n] = store->clips[i].score;
        n += 1;
        i += 1;
    }
    i = 0;
    while (i < n) {
        total += clip_duration(&clips[i]);
        score_sum += clips[i].score;
        if (lo < 0 || clips[i].score < lo) {
            lo = clips[i].score;
        }
        if (hi < 0 || clips[i].score > hi) {
            hi = clips[i].score;
        }
        i += 1;
    }
    int avg = 0;
    if (n > 0) {
        avg = score_sum / n;
    }
    int med = median_score(scores, n);
    int pairs = interval_pairs(clips, n);
    out_addf(out, "STATS %d %d %d %d %d %d %d", n, total, lo, hi, avg, med, pairs);
}
