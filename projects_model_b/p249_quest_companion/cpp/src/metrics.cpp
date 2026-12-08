#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::computeStats(const vector<Quest>& quests) {
    Stats stats;
    stats.count = static_cast<i64>(quests.size());
    i64 total = 0;
    vector<i64> values;
    values.reserve(quests.size());
    for (const Quest& quest : quests) {
        i64 progress = progressOf(quest);
        total += progress;
        values.push_back(progress);
        i64 score = scoreOf(quest);
        if (score > stats.topScore) {
            stats.topScore = score;
        }
        if (quest.status == ACTIVE) {
            stats.active += 1;
        } else if (quest.status == PAUSED) {
            stats.paused += 1;
        } else if (quest.status == COMPLETE) {
            stats.complete += 1;
        }
    }
    sort(values.begin(), values.end());
    if (stats.count > 0) {
        stats.mean = total / stats.count;
        stats.median = values[static_cast<size_t>((stats.count - 1) / 2)];
        stats.p90 = values[static_cast<size_t>(((stats.count - 1) * 90) / 100)];
    }
    return stats;
}

string engine::renderStats(const Stats& stats) {
    return "STATS count=" + to_string(stats.count) + " active=" + to_string(stats.active) +
        " paused=" + to_string(stats.paused) + " complete=" + to_string(stats.complete) +
        " mean_progress=" + to_string(stats.mean) + " median_progress=" + to_string(stats.median) +
        " p90_progress=" + to_string(stats.p90) + " top_score=" + to_string(stats.topScore);
}

string engine::renderQuest(const Quest& quest, size_t history) {
    return "QUEST id=" + quest.id + " name=" + quest.name + " category=" + quest.category +
        " difficulty=" + to_string(quest.difficulty) + " objectives=" + to_string(quest.objectives) +
        " tags=" + tagText(quest.tags) + " done=" + to_string(quest.done) + " status=" + quest.status +
        " progress=" + to_string(progressOf(quest)) + " score=" + to_string(scoreOf(quest)) +
        " history=" + to_string(history);
}

string engine::renderRegister(const Quest& quest, size_t history) {
    return "OK REGISTER id=" + quest.id + " name=" + quest.name + " category=" + quest.category +
        " difficulty=" + to_string(quest.difficulty) + " objectives=" + to_string(quest.objectives) +
        " tags=" + tagText(quest.tags) + " done=" + to_string(quest.done) + " status=" + quest.status +
        " progress=" + to_string(progressOf(quest)) + " score=" + to_string(scoreOf(quest)) +
        " history=" + to_string(history);
}

string engine::renderUpdate(const Quest& quest, size_t history) {
    return "OK UPDATE id=" + quest.id + " done=" + to_string(quest.done) + " status=" + quest.status +
        " progress=" + to_string(progressOf(quest)) + " score=" + to_string(scoreOf(quest)) +
        " history=" + to_string(history);
}

string engine::renderRollback(const Quest& quest, i64 steps, size_t history) {
    return "OK ROLLBACK id=" + quest.id + " steps=" + to_string(steps) + " done=" +
        to_string(quest.done) + " status=" + quest.status + " progress=" +
        to_string(progressOf(quest)) + " score=" + to_string(scoreOf(quest)) +
        " history=" + to_string(history);
}

string engine::renderMatch(const Quest& quest) {
    return "MATCH id=" + quest.id + " progress=" + to_string(progressOf(quest)) +
        " status=" + quest.status + " category=" + quest.category +
        " score=" + to_string(scoreOf(quest));
}

string engine::renderRank(size_t rank, const Quest& quest, const string& metric) {
    return "RANK rank=" + to_string(rank) + " id=" + quest.id +
        " value=" + to_string(metricValue(quest, metric));
}
