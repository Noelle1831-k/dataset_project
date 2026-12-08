#include "common.hpp"

namespace engine {

using namespace std;

MixMetrics summarize(const vector<i64> &values) {
    if (values.empty()) {
        return {0, 0, 0, 0, 0};
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    i64 count = static_cast<i64>(ordered.size());
    i64 mean = total / count;
    i64 middle = count / 2;
    i64 median = ordered[static_cast<size_t>(middle)];
    if (count % 2 == 0) {
        median = (ordered[static_cast<size_t>(middle - 1)] + median) / 2;
    }
    i64 maximum = ordered.back();
    i64 spread = maximum - ordered.front();
    return {count, mean, median, maximum, spread};
}

string render_mix_line(const vector<i64> &values) {
    MixMetrics stats = summarize(values);
    return "MIX count=" + to_string(stats.count) + " mean=" + to_string(stats.mean)
        + " median=" + to_string(stats.median) + " max=" + to_string(stats.maximum)
        + " spread=" + to_string(stats.spread);
}

string render_search_header(i64 count, const vector<i64> &values) {
    MixMetrics stats = summarize(values);
    return "SEARCH count=" + to_string(count) + " mean=" + to_string(stats.mean)
        + " median=" + to_string(stats.median) + " max=" + to_string(stats.maximum);
}

string format_delta(const Filter &preset) {
    return to_string(preset.r_shift) + "," + to_string(preset.g_shift) + ","
        + to_string(preset.b_shift);
}

string format_filter_line(const Filter &preset, i64 uses) {
    return "FILTER id=" + preset.filter_id + " category=" + preset.category
        + " strength=" + to_string(preset.strength_bp) + " delta="
        + format_delta(preset) + " uses=" + to_string(uses);
}

}  // namespace engine
