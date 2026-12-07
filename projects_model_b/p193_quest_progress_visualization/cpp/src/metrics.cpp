#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_reward(const vector<Quest>& quests) {
    vector<i64> rewards;
    rewards.reserve(quests.size());
    for (const Quest& quest : quests) rewards.push_back(quest.reward);
    std::sort(rewards.begin(), rewards.end());
    size_t count = rewards.size();
    if (count == 0) return 0;
    if (count % 2 == 1) return rewards[count / 2];
    return (rewards[count / 2 - 1] + rewards[count / 2]) / 2;
}

Metrics engine::evaluate_metrics(const vector<Quest>& quests, i64 xp) {
    Metrics metrics;
    metrics.count = static_cast<i64>(quests.size());
    metrics.xp = xp;
    i64 progress_total = 0;
    for (const Quest& quest : quests) {
        metrics.total_reward += quest.reward;
        progress_total += quest.percent_bps();
        if (quest.status == QuestState::Active) metrics.active += 1;
        if (quest.status == QuestState::Ready) metrics.ready += 1;
        if (quest.status == QuestState::Completed) metrics.completed += 1;
    }
    metrics.mean_reward = metrics.count > 0 ? metrics.total_reward / metrics.count : 0;
    metrics.median_reward = median_reward(quests);
    metrics.completion_bps = metrics.count > 0 ? (metrics.completed * 10000) / metrics.count : 0;
    metrics.avg_progress_bps = metrics.count > 0 ? progress_total / metrics.count : 0;
    for (const Quest& quest : quests) {
        if (quest.reward > metrics.mean_reward + 1000) metrics.outliers += 1;
    }
    return metrics;
}

static const Quest* top_quest(const vector<Quest>& quests) {
    if (quests.empty()) return nullptr;
    const Quest* best = &quests[0];
    for (const Quest& quest : quests) {
        if (quest.reward > best->reward ||
            (quest.reward == best->reward && quest.id < best->id)) {
            best = &quest;
        }
    }
    return best;
}

vector<string> engine::render_report(const vector<Quest>& quests, i64 xp) {
    Metrics metrics = evaluate_metrics(quests, xp);
    vector<string> lines;
    lines.push_back("REPORT quests=" + to_string(metrics.count) +
                    " active=" + to_string(metrics.active) +
                    " ready=" + to_string(metrics.ready) +
                    " completed=" + to_string(metrics.completed) +
                    " xp=" + to_string(xp));
    lines.push_back("METRICS mean_reward=" + to_string(metrics.mean_reward) +
                    " median_reward=" + to_string(metrics.median_reward) +
                    " completion_bps=" + to_string(metrics.completion_bps) +
                    " avg_progress_bps=" + to_string(metrics.avg_progress_bps) +
                    " outliers=" + to_string(metrics.outliers) +
                    " total_reward=" + to_string(metrics.total_reward));
    const Quest* best = top_quest(quests);
    if (best == nullptr) lines.push_back("TOP id=- reward=0 percent=0");
    else lines.push_back("TOP id=" + best->id + " reward=" + to_string(best->reward) +
                         " percent=" + to_string(best->percent_bps()));
    return lines;
}
