#include "common.h"

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

void met_score_stats(const int64_t *values, int count, ScoreStats *stats) {
    memset(stats, 0, sizeof(*stats));
    if (count <= 0) {
        return;
    }
    int64_t ordered[MAX_SCORES];
    int usable = count > MAX_SCORES ? MAX_SCORES : count;
    for (int index = 0; index < usable; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)usable, sizeof(int64_t), compare_scores);
    int64_t total = 0;
    for (int index = 0; index < usable; index++) {
        total += ordered[index];
    }
    stats->count = usable;
    stats->mean = total / usable;
    int middle = usable / 2;
    if (usable % 2 == 1) {
        stats->median = ordered[middle];
    } else {
        stats->median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    int64_t p90_index = (9 * usable + 9) / 10 - 1;
    stats->p90 = ordered[p90_index];
    for (int index = 0; index < usable; index++) {
        if (ordered[index] > stats->mean + 250) {
            stats->outliers++;
        }
    }
    stats->min = ordered[0];
    stats->max = ordered[usable - 1];
}

void met_format_stats(const char *game_code, int player_count,
                      const ScoreStats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS %s players=%d matches=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " min=%" PRId64
             " max=%" PRId64 " outliers=%" PRId64,
             game_code, player_count, stats->count, stats->mean,
             stats->median, stats->p90, stats->min, stats->max,
             stats->outliers);
}

void met_format_inspect(const Player *player, char *out, size_t cap) {
    int64_t average = dom_player_average(player);
    snprintf(out, cap,
             "INSPECT %s game=%s skill=%" PRId64 " strategy=%s"
             " matches=%" PRId64 " avg=%" PRId64 " best=%" PRId64
             " predict=%" PRId64,
             player->player_id, player->game_code, player->skill_bp,
             dom_strategy_name(player->strategy), player->matches,
             average, player->best, dom_projection(player, 4));
}

void met_format_rollback(int64_t requested, int64_t remaining,
                         char *out, size_t cap) {
    snprintf(out, cap, "OK ROLLBACK %" PRId64 " actions=%" PRId64,
             requested, remaining);
}
