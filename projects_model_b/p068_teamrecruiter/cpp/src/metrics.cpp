#include "common.hpp"
using namespace std;
using namespace engine;

static i64 mean_value(const vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

static i64 median_value(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static i64 nearest_rank(const vector<i64>& values, i64 percentile) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(percentile)) / 100;
    return ordered[index];
}

MetricsSummary engine::evaluate_metrics(const vector<Player>& players) {
    MetricsSummary summary;
    summary.roster = static_cast<i64>(players.size());
    if (players.empty()) return summary;
    vector<i64> skills;
    vector<i64> scores;
    for (const auto& player : players) {
        skills.push_back(player.skill);
        scores.push_back(player.score);
        if (player.score >= 80) summary.elite += 1;
    }
    summary.avg_skill = mean_value(skills);
    summary.median_skill = median_value(skills);
    summary.p90_skill = nearest_rank(skills, 90);
    summary.avg_score = mean_value(scores);
    summary.top_score = *max_element(scores.begin(), scores.end());
    return summary;
}

string engine::render_report(const MetricsSummary& summary, i64 budget, i64 slots) {
    return "OK REPORT roster=" + to_string(summary.roster) +
           " slots=" + to_string(slots) +
           " budget=" + to_string(budget) +
           " avg_skill=" + to_string(summary.avg_skill) +
           " median_skill=" + to_string(summary.median_skill) +
           " p90_skill=" + to_string(summary.p90_skill) +
           " avg_score=" + to_string(summary.avg_score) +
           " top_score=" + to_string(summary.top_score) +
           " elite=" + to_string(summary.elite);
}
