#include "app.h"

long long average_value(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

Stats compute_stats(Store *store) {
    Stats stats;
    QueryItem *items = NULL;
    int index = 0;
    long long total_bpm = 0;
    long long total_energy = 0;
    long long total_acoustic = 0;
    long long total_valence = 0;
    long long total_duration = 0;
    long long total_confidence = 0;
    memset(&stats, 0, sizeof(Stats));
    stats.count = store_count(store);
    strcpy(stats.top_genre, "NONE");
    if (stats.count == 0) {
        return stats;
    }
    items = (QueryItem *)malloc((size_t)stats.count * sizeof(QueryItem));
    if (items == NULL) {
        return stats;
    }
    all_predictions(store, classify, items, stats.count);
    for (index = 0; index < stats.count; index += 1) {
        total_bpm += items[index].track.bpm;
        total_energy += items[index].track.energy;
        total_acoustic += items[index].track.acoustic;
        total_valence += items[index].track.valence;
        total_duration += items[index].track.duration;
        total_confidence += items[index].prediction.confidence;
    }
    stats.avg_bpm = (int)average_value(total_bpm, stats.count);
    stats.avg_energy = (int)average_value(total_energy, stats.count);
    stats.avg_acoustic = (int)average_value(total_acoustic, stats.count);
    stats.avg_valence = (int)average_value(total_valence, stats.count);
    stats.avg_duration = (int)average_value(total_duration, stats.count);
    stats.avg_confidence = (int)average_value(total_confidence, stats.count);
    top_genre(store, classify, stats.top_genre, &stats.top_count);
    free(items);
    return stats;
}

void format_stats(const Stats *stats, char *out, int capacity) {
    snprintf(out, (size_t)capacity,
             "STATS %d %d %d %d %d %d %s %d %d",
             stats->count, stats->avg_bpm, stats->avg_energy,
             stats->avg_acoustic, stats->avg_valence, stats->avg_duration,
             stats->top_genre, stats->top_count, stats->avg_confidence);
}
