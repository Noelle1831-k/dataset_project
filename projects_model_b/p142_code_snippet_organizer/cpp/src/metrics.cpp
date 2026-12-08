#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Stats met_evaluate(const std::vector<i64> &scores) {
    Stats stats;
    vector<i64> values = scores;
    sort(values.begin(), values.end());
    stats.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.mean = total / stats.count;
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    i64 index = (9 * stats.count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    stats.p90 = values[static_cast<size_t>(index)];
    i64 outliers = 0;
    for (i64 value : values) {
        if (value * 4 < stats.mean * 3) {
            outliers += 1;
        }
    }
    stats.outliers = outliers;
    return stats;
}

std::vector<std::string> met_report(const Registry &store) {
    vector<Snippet> records = store.records();
    vector<i64> scores;
    scores.reserve(records.size());
    for (const Snippet &row : records) {
        scores.push_back(row.score);
    }
    Stats stats = met_evaluate(scores);
    vector<pair<string, int>> pairs = store.lang_pairs();
    string summary = "REPORT count=" + to_string(stats.count) + " langs=" + to_string(pairs.size()) +
                     " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
                     " p90=" + to_string(stats.p90) + " outliers=" + to_string(stats.outliers);
    if (pairs.empty()) {
        return {summary, "LANGS"};
    }
    string rendered;
    for (size_t index = 0; index < pairs.size(); ++index) {
        if (index > 0) {
            rendered.push_back(' ');
        }
        rendered += pairs[index].first + "=" + to_string(pairs[index].second);
    }
    return {summary, "LANGS " + rendered};
}

} // namespace engine
