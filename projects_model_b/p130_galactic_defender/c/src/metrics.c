#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_floor_mean(int64_t total, int64_t count) {
    if (count <= 0) return 0;
    return total / count;
}

int64_t met_lower_median(int64_t *values, int count) {
    if (count <= 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    return values[(count - 1) / 2];
}

Metrics met_compute(const Registry *registry, int64_t history) {
    Metrics metrics;
    memset(&metrics, 0, sizeof(metrics));
    int64_t scores[MAX_PILOTS];
    int64_t hulls[MAX_PILOTS];
    int score_count = 0;
    int hull_count = 0;
    int64_t score_total = 0;
    int64_t hull_total = 0;
    metrics.pilots = registry->pilot_count;
    metrics.sectors = registry->sector_count;
    metrics.active = srch_active_count(registry);
    metrics.cleared = srch_count_status(registry, SECTOR_CLEARED);
    for (int i = 0; i < registry->pilot_count; ++i) {
        const Pilot *pilot = &registry->pilots[i];
        scores[score_count++] = pilot->score;
        hulls[hull_count++] = pilot->hull;
        score_total += pilot->score;
        hull_total += pilot->hull;
        metrics.kills += pilot->kills;
    }
    metrics.mean_score = met_floor_mean(score_total, metrics.pilots);
    metrics.median_score = met_lower_median(scores, score_count);
    metrics.mean_hull = met_floor_mean(hull_total, metrics.pilots);
    metrics.power = srch_total_power(registry);
    metrics.history = history;
    return metrics;
}

void met_stats_line(const Metrics *metrics, char *line, size_t size) {
    snprintf(line, size,
             "STATS pilots=%" PRId64 " active=%" PRId64
             " sectors=%" PRId64 " cleared=%" PRId64
             " kills=%" PRId64 " mean_score=%" PRId64
             " median_score=%" PRId64 " mean_hull=%" PRId64
             " power=%" PRId64 " history=%" PRId64,
             metrics->pilots, metrics->active, metrics->sectors,
             metrics->cleared, metrics->kills, metrics->mean_score,
             metrics->median_score, metrics->mean_hull, metrics->power,
             metrics->history);
}

void met_rank_row(int64_t place, const Pilot *pilot, const char *metric,
                  char *line, size_t size) {
    int64_t value = 0;
    srch_metric_value(pilot, metric, &value);
    snprintf(line, size,
             "%" PRId64 " pilot=%s metric=%s value=%" PRId64
             " score=%" PRId64 " kills=%" PRId64 " hull=%" PRId64
             " status=%s",
             place, pilot->ident, metric, value, pilot->score, pilot->kills,
             pilot->hull, pilot_state_text(pilot->status));
}
