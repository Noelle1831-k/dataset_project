#include "common.hpp"

using namespace std;
using namespace engine;

Stats MetricsCalculator::compute() const {
    Stats stats;
    const i64 count = registry_.count();
    Totals totals = registry_.totals();
    stats.layers = count;
    stats.strokes = totals.strokes;
    stats.erases = totals.erases;
    stats.coverage = totals.coverage;
    if (count == 0) return stats;
    vector<i64> values;
    for (const auto &row : registry_.all()) values.push_back(row.second.coverage);
    sort(values.begin(), values.end());
    const i64 middle = count / 2;
    stats.median = count % 2 == 0 ? (values[middle - 1] + values[middle]) / 2 : values[middle];
    stats.mean = totals.coverage / count;
    stats.maximum = values.back();
    return stats;
}

vector<string> MetricsCalculator::render(i64 top_count) const {
    Stats stats = compute();
    vector<string> lines;
    lines.push_back("STATS layers=" + to_string(stats.layers) + " strokes=" + to_string(stats.strokes)
                    + " erases=" + to_string(stats.erases) + " coverage=" + to_string(stats.coverage)
                    + " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
                    + " max=" + to_string(stats.maximum));
    const vector<Layer> ranked = leaderboard(registry_, top_count);
    for (size_t index = 0; index < ranked.size(); index += 1) {
        const Layer &layer = ranked[index];
        lines.push_back("TOP " + to_string(index + 1) + " id=" + layer.layer_id
                        + " coverage=" + to_string(layer.coverage) + " z=" + to_string(layer.z));
    }
    return lines;
}
