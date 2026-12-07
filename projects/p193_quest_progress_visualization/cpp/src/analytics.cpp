#include "app.hpp"

QuestStats collect_stats(const State &state) {
    QuestStats stats;
    stats.total = static_cast<int>(state.quests.size());
    stats.active = 0;
    stats.done = 0;
    stats.done_reward = 0;
    stats.pending_reward = 0;
    int total_pct = 0;
    for (const Quest &quest : state.quests) {
        total_pct += quest_percent(quest);
        if (quest.progress >= quest.target) {
            stats.done += 1;
            stats.done_reward += quest.reward;
        } else {
            stats.active += 1;
            stats.pending_reward += quest.reward;
        }
    }
    stats.avg_pct = 0;
    if (stats.total > 0) {
        stats.avg_pct = total_pct / stats.total;
    }
    const Quest *best = best_quest(state);
    stats.best_id = best == nullptr ? 0 : best->qid;
    return stats;
}

std::string format_stats(const State &state) {
    QuestStats stats = collect_stats(state);
    return "S total=" + std::to_string(stats.total)
        + " active=" + std::to_string(stats.active)
        + " done=" + std::to_string(stats.done)
        + " done_reward=" + std::to_string(stats.done_reward)
        + " pending_reward=" + std::to_string(stats.pending_reward)
        + " avg_pct=" + std::to_string(stats.avg_pct)
        + " best=" + std::to_string(stats.best_id);
}
