#include "app.h"

static void sort_scores(int *scores, int count) {
    for (int i = 1; i < count; i += 1) {
        int held = scores[i];
        int j = i - 1;
        while (j >= 0 && scores[j] > held) {
            scores[j + 1] = scores[j];
            j -= 1;
        }
        scores[j + 1] = held;
    }
}

void compute_stats(const Store *store, Stats *stats) {
    stats->n = store->count;
    stats->avg = 0;
    stats->median = 0;
    stats->max_score = 0;
    stats->delay_total = 0;
    stats->incident_total = 0;
    stats->free_count = count_by_status(store, "FREE");
    stats->moderate_count = count_by_status(store, "MODERATE");
    stats->heavy_count = count_by_status(store, "HEAVY");
    stats->severe_count = count_by_status(store, "SEVERE");
    if (stats->n == 0) {
        return;
    }
    int scores[MAX_SEGMENTS];
    long long total = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Segment *segment = &store->items[i];
        scores[i] = segment->score;
        total += segment->score;
        stats->delay_total += segment->delay;
        stats->incident_total += segment->incidents;
    }
    sort_scores(scores, stats->n);
    stats->avg = (int)(total / stats->n);
    int middle = stats->n / 2;
    if (stats->n % 2 == 1) {
        stats->median = scores[middle];
    } else {
        stats->median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats->max_score = scores[stats->n - 1];
}

void format_stats(const Stats *stats, char *buffer, size_t size) {
    snprintf(buffer, size, "STATS %d %d %d %d %lld %d %d %d %d %d",
             stats->n, stats->avg, stats->median, stats->max_score,
             stats->delay_total, stats->incident_total, stats->free_count,
             stats->moderate_count, stats->heavy_count, stats->severe_count);
}
