/* Aggregate report metrics: totals, floored means, integer medians. */

#include "app.h"

static int cmp_length(const void *pa, const void *pb) {
    long long a = *(const long long *)pa;
    long long b = *(const long long *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Metrics summarise(const Store *store) {
    Metrics metrics;
    metrics.videos = 0;
    metrics.generated = 0;
    metrics.segs = 0;
    metrics.dur = 0;
    metrics.mean = 0;
    metrics.median = 0;
    metrics.over = 0;
    metrics.words = 0;
    long long lengths[MAX_VIDEOS * MAX_SEGMENTS];
    int length_count = 0;
    long long score_sum = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Video *video = &store->videos[i];
        metrics.videos += 1;
        metrics.dur += video->dur;
        if (video->generated) {
            metrics.generated += 1;
            score_sum += video->score;
        }
        for (int j = 0; j < video->seg_count; j += 1) {
            const Segment *seg = &video->segs[j];
            long long span = seg->end - seg->start;
            lengths[length_count] = span;
            length_count += 1;
            metrics.segs += 1;
            const char *pos = seg->text;
            int inside = 0;
            while (*pos != '\0') {
                if (*pos == ' ') {
                    inside = 0;
                } else if (!inside) {
                    metrics.words += 1;
                    inside = 1;
                }
                pos += 1;
            }
            if ((long long)strlen(seg->text) > char_budget(span)) {
                metrics.over += 1;
            }
        }
    }
    if (metrics.generated > 0) {
        metrics.mean = score_sum / metrics.generated;
    }
    if (length_count > 0) {
        qsort(lengths, (size_t)length_count, sizeof(long long), cmp_length);
        int mid = length_count / 2;
        if (length_count % 2 == 1) {
            metrics.median = lengths[mid];
        } else {
            metrics.median = (lengths[mid - 1] + lengths[mid]) / 2;
        }
    }
    return metrics;
}

void print_stats(const Metrics *metrics) {
    printf("OK STATS %lld %lld %lld %lld %lld %lld %lld %lld\n",
           metrics->videos, metrics->generated, metrics->segs, metrics->dur,
           metrics->mean, metrics->median, metrics->over, metrics->words);
}

int handle_stats(Store *store, char args[][MAX_TOKEN], int nargs) {
    (void)args;
    if (nargs != 0) {
        printf("ERR ARG\n");
        return 0;
    }
    Metrics metrics = summarise(store);
    print_stats(&metrics);
    return 1;
}
