#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median_sorted(const vector<i64> &values) {
    size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    size_t middle = n / 2;
    if (n % 2 == 1) {
        return values[middle];
    }
    return trunc_div(values[middle - 1] + values[middle], 2);
}

i64 engine::percentile_sorted(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>((percent * static_cast<i64>(values.size() - 1)) / 100);
    return values[index];
}

Stats engine::summarize(const Dataset &dataset) {
    vector<i64> values;
    values.reserve(dataset.rows.size());
    for (const auto &entry : dataset.rows) {
        values.push_back(entry.second.value);
    }
    sort(values.begin(), values.end());
    Stats stats;
    stats.rows = values.size();
    if (values.empty()) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.sum = total;
    stats.mean = trunc_div(total, static_cast<i64>(values.size()));
    stats.median = median_sorted(values);
    stats.p25 = percentile_sorted(values, 25);
    stats.p75 = percentile_sorted(values, 75);
    stats.min_value = values.front();
    stats.max_value = values.back();
    vector<i64> deviations;
    deviations.reserve(values.size());
    for (i64 value : values) {
        i64 delta = value - stats.median;
        if (delta < 0) {
            delta = -delta;
        }
        deviations.push_back(delta);
    }
    sort(deviations.begin(), deviations.end());
    i64 mad = median_sorted(deviations);
    for (i64 value : values) {
        i64 delta = value - stats.median;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > 2 * mad) {
            stats.outliers += 1;
        }
    }
    return stats;
}

string engine::format_report(const string &dataset_id, const Stats &stats) {
    return "REPORT " + dataset_id + " rows=" + to_string(stats.rows) +
           " sum=" + to_string(stats.sum) + " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) + " p25=" + to_string(stats.p25) +
           " p75=" + to_string(stats.p75) + " min=" + to_string(stats.min_value) +
           " max=" + to_string(stats.max_value) + " outliers=" + to_string(stats.outliers);
}

vector<string> engine::format_filter(const vector<Observation> &matches) {
    i64 total = 0;
    for (const Observation &observation : matches) {
        total += observation.value;
    }
    vector<string> lines;
    lines.push_back("FILTER " + to_string(matches.size()) + " " + to_string(total));
    for (const Observation &observation : matches) {
        lines.push_back(observation.key + " " + to_string(observation.value) + " " + observation.tag);
    }
    return lines;
}

i64 engine::compute_spread(const Stats &stats) {
    return stats.max_value - stats.min_value;
}
