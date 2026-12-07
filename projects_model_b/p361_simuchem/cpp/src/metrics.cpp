#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

i64 engine::met_mean_floor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median_floor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = (ordered.size() - 1) / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle] + ordered[middle + 1]) / 2;
}

i64 engine::met_percentile_nearest(const vector<i64> &values, int percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(percent)) / 100;
    return ordered[index];
}

i64 engine::met_outlier_count(const vector<i64> &values) {
    if (values.size() < 4) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 q1 = ordered[(ordered.size() - 1) / 4];
    i64 q3 = ordered[(3 * (ordered.size() - 1)) / 4];
    i64 spread = q3 - q1;
    i64 low_fence = q1 - (3 * spread) / 2;
    i64 high_fence = q3 + (3 * spread) / 2;
    i64 total = 0;
    for (i64 value : ordered) {
        if (value < low_fence || value > high_fence) {
            total += 1;
        }
    }
    return total;
}

vector<string> engine::met_summary_lines(const vector<Reaction> &items,
                                         i64 total_runs) {
    vector<i64> scores;
    vector<i64> yields;
    for (const Reaction &item : items) {
        scores.push_back(item.score);
        yields.push_back(item.last_yield);
    }
    return {"SUMMARY count=" + to_string(items.size()) +
            " runs=" + to_string(total_runs) +
            " avg_yield=" + to_string(met_mean_floor(yields)) +
            " avg_score=" + to_string(met_mean_floor(scores))};
}

vector<string> engine::met_stats_lines(const vector<Reaction> &items) {
    vector<i64> scores;
    for (const Reaction &item : items) {
        scores.push_back(item.score);
    }
    i64 low = scores.empty() ? 0 : *min_element(scores.begin(), scores.end());
    i64 high = scores.empty() ? 0 : *max_element(scores.begin(), scores.end());
    return {"STATS n=" + to_string(scores.size()) + " min=" + to_string(low) +
            " max=" + to_string(high) +
            " mean=" + to_string(met_mean_floor(scores)) +
            " median=" + to_string(met_median_floor(scores)) +
            " p90=" + to_string(met_percentile_nearest(scores, 90)) +
            " outliers=" + to_string(met_outlier_count(scores))};
}

vector<string> engine::met_top_lines(const vector<Reaction> &items, int k) {
    vector<Ranked> entries = srch_top_k(items, k);
    vector<string> lines;
    for (const Ranked &entry : entries) {
        const Reaction &item = entry.item;
        lines.push_back("TOP rank=" + to_string(entry.position) +
                        " id=" + item.ident +
                        " score=" + to_string(item.score) +
                        " yield=" + to_string(item.last_yield) +
                        " runs=" + to_string(item.runs));
    }
    lines.push_back("TOP shown=" + to_string(entries.size()) +
                    " total=" + to_string(items.size()));
    return lines;
}

vector<string> engine::met_range_lines(const vector<Reaction> &items, i64 low,
                                       i64 high) {
    vector<Reaction> matches = srch_filter_range(items, low, high);
    vector<string> lines;
    for (size_t index = 0; index < matches.size(); ++index) {
        const Reaction &item = matches[index];
        lines.push_back("MATCH rank=" + to_string(index + 1) +
                        " id=" + item.ident +
                        " score=" + to_string(item.score) +
                        " yield=" + to_string(item.last_yield));
    }
    lines.push_back("RANGE matches=" + to_string(matches.size()) +
                    " total=" + to_string(items.size()));
    return lines;
}
