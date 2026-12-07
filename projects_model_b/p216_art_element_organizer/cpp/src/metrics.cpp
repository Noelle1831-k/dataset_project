#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 nearest_rank(const vector<i64>& values, i64 percentile) {
    if (values.empty()) return 0;
    const i64 size = static_cast<i64>(values.size());
    i64 rank = (percentile * size + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > size) rank = size;
    return values[static_cast<size_t>(rank - 1)];
}
}

Stats engine::compute_stats(const vector<Element>& items) {
    Stats stats;
    if (items.empty()) return stats;
    vector<i64> values;
    for (const Element& item : items) values.push_back(item.weight);
    sort(values.begin(), values.end());
    stats.count = static_cast<i64>(values.size());
    for (i64 value : values) stats.total_weight += value;
    stats.mean = stats.total_weight / stats.count;
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    stats.p90 = nearest_rank(values, 90);
    stats.p95 = nearest_rank(values, 95);
    stats.maximum = values.back();
    stats.minimum = values.front();
    stats.spread = stats.maximum - stats.minimum;
    for (i64 value : values) {
        i64 difference = value - stats.mean;
        if (difference < 0) difference = -difference;
        if (difference > 200) ++stats.outliers;
    }
    return stats;
}

vector<string> engine::render_stats(const Stats& stats) {
    return {
        "COUNT " + to_string(stats.count),
        "TOTAL_WEIGHT " + to_string(stats.total_weight),
        "MEAN " + to_string(stats.mean),
        "MEDIAN " + to_string(stats.median),
        "P90 " + to_string(stats.p90),
        "P95 " + to_string(stats.p95),
        "MAX " + to_string(stats.maximum),
        "MIN " + to_string(stats.minimum),
        "SPREAD " + to_string(stats.spread),
        "OUTLIERS " + to_string(stats.outliers),
    };
}

vector<string> engine::render_elements(const vector<Element>& items) {
    if (items.empty()) return {"EMPTY"};
    vector<string> lines;
    for (const Element& item : items) {
        lines.push_back(item.id + " " + item.kind + " " + item.tag + " "
                        + to_string(item.weight) + " " + item.name);
    }
    return lines;
}

vector<string> engine::render_ranked(const vector<Element>& items) {
    if (items.empty()) return {"EMPTY"};
    vector<string> lines;
    for (size_t index = 0; index < items.size(); ++index) {
        const Element& item = items[index];
        lines.push_back(to_string(index + 1) + " " + item.id + " "
                        + to_string(item.weight) + " " + item.name);
    }
    return lines;
}
