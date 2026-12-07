#include "app.h"

void collect_stats(const State *state, QuestStats *stats) {
    stats->total = state->count;
    stats->active = 0;
    stats->done = 0;
    stats->done_reward = 0;
    stats->pending_reward = 0;
    int total_pct = 0;
    int index = 0;
    while (index < state->count) {
        const Quest *quest = &state->quests[index];
        total_pct += quest_percent(quest);
        if (quest->progress >= quest->target) {
            stats->done += 1;
            stats->done_reward += quest->reward;
        } else {
            stats->active += 1;
            stats->pending_reward += quest->reward;
        }
        index += 1;
    }
    stats->avg_pct = 0;
    if (stats->total > 0) {
        stats->avg_pct = total_pct / stats->total;
    }
    const Quest *best = best_quest(state);
    stats->best_id = best == NULL ? 0 : best->qid;
}

void format_stats(const State *state, char *output, size_t output_size) {
    QuestStats stats;
    collect_stats(state, &stats);
    snprintf(output, output_size,
             "S total=%d active=%d done=%d done_reward=%d pending_reward=%d avg_pct=%d best=%d",
             stats.total, stats.active, stats.done, stats.done_reward,
             stats.pending_reward, stats.avg_pct, stats.best_id);
}
