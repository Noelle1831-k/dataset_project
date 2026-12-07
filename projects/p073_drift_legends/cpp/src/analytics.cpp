#include "app.hpp"

#include <algorithm>

Stats computeStats(const std::vector<Run> &runs) {
    Stats stats;
    stats.runs = static_cast<int>(runs.size());
    stats.total = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.max = 0;
    stats.min = 0;
    stats.topCombo = 0;
    stats.cars = 0;
    stats.tracks = 0;
    if (stats.runs == 0) {
        return stats;
    }
    std::vector<long long> scores;
    int topCombo = 0;
    for (std::size_t i = 0; i < runs.size(); ++i) {
        scores.push_back(runs[i].score);
        if (runs[i].maxCombo > topCombo) {
            topCombo = runs[i].maxCombo;
        }
    }
    std::sort(scores.begin(), scores.end());
    long long total = totalScore(runs);
    std::size_t middle = static_cast<std::size_t>(stats.runs / 2);
    long long median = scores[middle];
    if (stats.runs % 2 == 0) {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats.total = total;
    stats.mean = total / stats.runs;
    stats.median = median;
    stats.max = scores[scores.size() - 1];
    stats.min = scores[0];
    stats.topCombo = topCombo;
    stats.cars = static_cast<int>(collectIds(runs, true).size());
    stats.tracks = static_cast<int>(collectIds(runs, false).size());
    return stats;
}

std::string formatStats(const Stats &stats) {
    std::string out = "STATS runs=" + std::to_string(stats.runs);
    out += " total=" + std::to_string(stats.total);
    out += " mean=" + std::to_string(stats.mean);
    out += " median=" + std::to_string(stats.median);
    out += " max=" + std::to_string(stats.max);
    out += " min=" + std::to_string(stats.min);
    out += " top_combo=" + std::to_string(stats.topCombo);
    out += " cars=" + std::to_string(stats.cars);
    out += " tracks=" + std::to_string(stats.tracks);
    return out;
}
