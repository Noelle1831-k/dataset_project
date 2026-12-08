#include "common.hpp"

using namespace std;

namespace engine {

i64 metricsMean(const vector<i64>& scores) {
    if (scores.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    return total / static_cast<i64>(scores.size());
}

i64 metricsMedian(const vector<i64>& scores) {
    if (scores.empty()) {
        return 0;
    }
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 metricsP90(const vector<i64>& scores) {
    if (scores.empty()) {
        return 0;
    }
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    i64 index = (90 * static_cast<i64>(ordered.size()) + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    return ordered[static_cast<size_t>(index)];
}

Summary metricsSummarize(const vector<Player*>& players) {
    Summary summary;
    summary.count = static_cast<i64>(players.size());
    vector<i64> scores;
    scores.reserve(players.size());
    for (const Player* player : players) {
        summary.goals += player->goals;
        summary.assists += player->assists;
        summary.saves += player->saves;
        scores.push_back(domainScore(*player));
    }
    summary.meanScore = metricsMean(scores);
    summary.medianScore = metricsMedian(scores);
    summary.p90Score = metricsP90(scores);
    for (i64 value : scores) {
        if (summary.meanScore > 0 && value > summary.meanScore * 2) {
            ++summary.outliers;
        }
    }
    return summary;
}

string metricsFormatPlayer(const Player& player) {
    return "PLAYER id=" + player.pid + " name=" + player.name + " sport=" +
           player.sport + " role=" + player.role + " goals=" +
           to_string(player.goals) + " assists=" + to_string(player.assists) +
           " saves=" + to_string(player.saves) + " score=" +
           to_string(domainScore(player));
}

string metricsFormatRank(int index, const Player& player,
                         const string& metric) {
    return "RANK n=" + to_string(index) + " id=" + player.pid + " name=" +
           player.name + " value=" + to_string(domainMetric(player, metric));
}

string metricsFormatSummary(const Summary& summary) {
    return "SUMMARY count=" + to_string(summary.count) + " goals=" +
           to_string(summary.goals) + " assists=" + to_string(summary.assists) +
           " saves=" + to_string(summary.saves) + " mean_score=" +
           to_string(summary.meanScore) + " median_score=" +
           to_string(summary.medianScore) + " p90_score=" +
           to_string(summary.p90Score) + " outliers=" +
           to_string(summary.outliers);
}

}  // namespace engine
