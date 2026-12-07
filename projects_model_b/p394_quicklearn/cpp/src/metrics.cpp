#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::median_value(const vector<i64> &sorted_values) {
    const size_t count = sorted_values.size();
    if (count % 2 == 1) return sorted_values[count / 2];
    return (sorted_values[count / 2 - 1] + sorted_values[count / 2]) / 2;
}

i64 engine::percentile90(const vector<i64> &sorted_values) {
    const size_t count = sorted_values.size();
    const size_t index = static_cast<size_t>((90 * static_cast<i64>(count) + 99) / 100 - 1);
    return sorted_values[index];
}

Outcome engine::build_report(const Registry &registry) {
    vector<Entry> entries = registry.all();
    vector<i64> ratings;
    vector<i64> scores;
    for (const Entry &entry : entries) {
        ratings.push_back(entry.rating);
        scores.push_back(quick_score(entry));
    }
    sort(ratings.begin(), ratings.end());
    sort(scores.begin(), scores.end());
    i64 median = 0;
    i64 p90 = 0;
    if (!ratings.empty()) {
        median = median_value(ratings);
        p90 = percentile90(ratings);
    }
    string line = "OK REPORT total=" + to_string(entries.size())
        + " categories=" + to_string(registry.category_count())
        + " mean_rating=" + to_string(mean_value(ratings))
        + " median_rating=" + to_string(median)
        + " p90_rating=" + to_string(p90)
        + " mean_score=" + to_string(mean_value(scores));
    return Outcome{{line}, false};
}
