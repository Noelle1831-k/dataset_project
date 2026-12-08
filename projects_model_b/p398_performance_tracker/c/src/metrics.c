#include "common.h"

void met_report(const Player *player, int updates, ReportStats *stats) {
    int64_t ordered[METRIC_COUNT];
    for (int i = 0; i < METRIC_COUNT; ++i) {
        ordered[i] = player->metrics[i];
        stats->values[i] = player->metrics[i];
    }
    for (int i = 1; i < METRIC_COUNT; ++i) {
        int64_t item = ordered[i];
        int j = i;
        while (j > 0 && ordered[j - 1] > item) {
            ordered[j] = ordered[j - 1];
            j -= 1;
        }
        ordered[j] = item;
    }
    stats->total = dom_total(player);
    stats->mean = stats->total / METRIC_COUNT;
    stats->median = ordered[METRIC_COUNT / 2];
    stats->spread = ordered[METRIC_COUNT - 1] - ordered[0];
    dom_best_metric(player, stats->best);
    stats->band = dom_band(stats->total);
    stats->updates = updates;
}

void met_render_report(const Player *player, const ReportStats *stats, char *out,
                       size_t cap) {
    snprintf(out, cap,
             "OK REPORT player=%s sport=%s speed=%" PRId64 " agility=%" PRId64
             " accuracy=%" PRId64 " total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " spread=%" PRId64 " best=%s band=%s updates=%d",
             player->name, player->sport, stats->values[0], stats->values[1],
             stats->values[2], stats->total, stats->mean, stats->median,
             stats->spread, stats->best, stats->band, stats->updates);
}

void met_render_filter(const char *metric, int64_t minimum, const char *sport,
                       int64_t limit, int matched, const char *entries, char *out,
                       size_t cap) {
    snprintf(out, cap,
             "OK FILTER metric=%s min=%" PRId64 " sport=%s limit=%" PRId64
             " matched=%d entries=%s",
             metric, minimum, sport, limit, matched, entries);
}

void met_render_leaderboard(const char *metric, int64_t top, int available,
                            const char *entries, char *out, size_t cap) {
    snprintf(out, cap,
             "OK LEADERBOARD metric=%s top=%" PRId64 " available=%d entries=%s",
             metric, top, available, entries);
}
