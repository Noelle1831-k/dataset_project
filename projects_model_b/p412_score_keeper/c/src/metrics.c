#include "common.h"

static int64_t nearest_rank(const int64_t *values, int count, int64_t numerator,
                            int64_t denominator) {
    int64_t rank = ((int64_t)count * numerator + denominator - 1) / denominator;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > (int64_t)count) {
        rank = (int64_t)count;
    }
    return values[rank - 1];
}

MetricStats met_compute(const Team **teams, int count, int64_t history) {
    MetricStats stats;
    memset(&stats, 0, sizeof(stats));
    stats.history = history;
    if (count == 0) {
        return stats;
    }
    int64_t scores[MAX_TEAMS];
    int64_t total_score = 0;
    int64_t total_ticks = 0;
    int64_t total_updates = 0;
    for (int index = 0; index < count; ++index) {
        scores[index] = teams[index]->score;
        total_score += teams[index]->score;
        total_ticks += teams[index]->ticks;
        total_updates += teams[index]->updates;
    }
    for (int index = 1; index < count; ++index) {
        int64_t value = scores[index];
        int position = index - 1;
        while (position >= 0 && scores[position] > value) {
            scores[position + 1] = scores[position];
            position -= 1;
        }
        scores[position + 1] = value;
    }
    stats.teams = count;
    stats.updates = total_updates;
    stats.score_sum = total_score;
    stats.score_mean = total_score / count;
    stats.score_median = scores[(count - 1) / 2];
    stats.score_p90 = nearest_rank(scores, count, 90, 100);
    for (int index = 0; index < count; ++index) {
        if (scores[index] > stats.score_p90) {
            stats.outliers += 1;
        }
    }
    stats.ticks_sum = total_ticks;
    stats.ticks_mean = total_ticks / count;
    stats.spread = scores[count - 1] - scores[0];
    return stats;
}

void met_render(const MetricStats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT teams=%d updates=%" PRId64 " score_sum=%" PRId64
             " score_mean=%" PRId64 " score_median=%" PRId64
             " score_p90=%" PRId64 " outliers=%" PRId64
             " ticks_sum=%" PRId64 " ticks_mean=%" PRId64
             " spread=%" PRId64 " history=%" PRId64,
             stats->teams, stats->updates, stats->score_sum, stats->score_mean,
             stats->score_median, stats->score_p90, stats->outliers,
             stats->ticks_sum, stats->ticks_mean, stats->spread, stats->history);
}
