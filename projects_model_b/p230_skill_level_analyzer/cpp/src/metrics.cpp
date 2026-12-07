#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::calculate_stats(const vector<i64>& values) {
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    const i64 count = static_cast<i64>(ordered.size());
    stats.mean = total / count;
    stats.median = ordered[static_cast<size_t>((count - 1) / 2)];
    const i64 p90_rank = (90 * count + 99) / 100;
    stats.p90 = ordered[static_cast<size_t>(p90_rank - 1)];
    stats.maximum = ordered.back();
    stats.minimum = ordered.front();
    i64 outliers = 0;
    for (i64 value : ordered) {
        i64 deviation = value - stats.mean;
        if (deviation < 0) {
            deviation = -deviation;
        }
        if (deviation > kOutlierMargin) {
            outliers += 1;
        }
    }
    stats.outliers = outliers;
    return stats;
}

vector<string> engine::evaluate_report(const SkillRegistry& registry) {
    vector<Skill> items = registry.all();
    vector<i64> scores;
    scores.reserve(items.size());
    for (const Skill& item : items) {
        scores.push_back(score_of(item));
    }
    const Bands bands = registry.bands();
    const Stats stats = calculate_stats(scores);
    vector<string> output;
    output.push_back("SUMMARY skills=" + to_string(items.size()) +
                     " ready=" + to_string(bands.ready) +
                     " training=" + to_string(bands.training) +
                     " blocked=" + to_string(bands.blocked));
    output.push_back("STATS mean=" + to_string(stats.mean) +
                     " median=" + to_string(stats.median) +
                     " p90=" + to_string(stats.p90) +
                     " max=" + to_string(stats.maximum) +
                     " min=" + to_string(stats.minimum) +
                     " outliers=" + to_string(stats.outliers));
    return output;
}
