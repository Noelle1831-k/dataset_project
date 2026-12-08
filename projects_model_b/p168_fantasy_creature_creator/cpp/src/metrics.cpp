#include "common.hpp"

using namespace std;
using namespace engine;

i64 ScoreCalculator::operator()(const Creature &creature) const {
    return score_of(creature);
}

Stats engine::evaluate_metrics(const vector<Creature> &population) {
    Stats stats;
    vector<i64> values;
    values.reserve(population.size());
    for (const Creature &creature : population) {
        values.push_back(score_of(creature));
    }
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    stats.count = count;
    if (count == 0) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.mean = total / count;
    i64 middle = count / 2;
    if (count % 2 == 1) {
        stats.median = values[static_cast<size_t>(middle)];
    } else {
        stats.median = (values[static_cast<size_t>(middle - 1)] + values[static_cast<size_t>(middle)]) / 2;
    }
    stats.p90 = values[static_cast<size_t>(((count - 1) * 90) / 100)];
    stats.min = values.front();
    stats.max = values.back();
    i64 dispersion = 0;
    for (i64 value : values) {
        dispersion += labs(value - stats.mean);
    }
    i64 average_deviation = dispersion / count;
    if (average_deviation > 0) {
        i64 threshold = 2 * average_deviation;
        for (i64 value : values) {
            if (labs(value - stats.mean) > threshold) {
                stats.outliers += 1;
            }
        }
    }
    return stats;
}

vector<pair<string, i64>> engine::count_species(const vector<Creature> &population) {
    map<string, i64> counts;
    for (const Creature &creature : population) {
        counts[creature.species] += 1;
    }
    vector<pair<string, i64>> rows;
    for (const auto &entry : counts) {
        rows.push_back({entry.first, entry.second});
    }
    return rows;
}

string engine::render_stats(const Stats &stats,
                            const vector<pair<string, i64>> &species) {
    string members;
    for (size_t i = 0; i < species.size(); ++i) {
        if (i > 0) {
            members += ",";
        }
        members += species[i].first + "=" + to_string(species[i].second);
    }
    return "STATS count=" + to_string(stats.count)
        + " mean=" + to_string(stats.mean)
        + " median=" + to_string(stats.median)
        + " p90=" + to_string(stats.p90)
        + " min=" + to_string(stats.min)
        + " max=" + to_string(stats.max)
        + " outliers=" + to_string(stats.outliers)
        + " species=[" + members + "]";
}
