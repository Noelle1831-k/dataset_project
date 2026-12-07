#include "common.hpp"

using namespace std;
namespace engine {

namespace {
struct ColumnStats {
    i64 low = 0;
    i64 high = 0;
    i64 meanMilli = 0;
    i64 medianMilli = 0;
    i64 mad = 0;
    i64 outliers = 0;
};

i64 median_value(const vector<i64>& sorted) {
    const size_t count = sorted.size();
    const size_t middle = count / 2;
    if (count % 2 == 1) {
        return sorted[middle];
    }
    return met_floor_div(sorted[middle - 1] + sorted[middle], 2);
}

ColumnStats compute_stats(const vector<i64>& values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    ColumnStats stats;
    stats.low = ordered.front();
    stats.high = ordered.back();
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    stats.meanMilli = met_floor_div(total * 1000, static_cast<i64>(ordered.size()));
    const i64 median = median_value(ordered);
    if (ordered.size() % 2 == 1) {
        stats.medianMilli = median * 1000;
    } else {
        const size_t middle = ordered.size() / 2;
        stats.medianMilli = met_floor_div((ordered[middle - 1] + ordered[middle]) * 1000, 2);
    }
    vector<i64> deviations;
    for (i64 value : ordered) {
        deviations.push_back(llabs(value - median));
    }
    sort(deviations.begin(), deviations.end());
    stats.mad = median_value(deviations);
    for (i64 value : ordered) {
        if (llabs(value - median) > 2 * stats.mad) {
            stats.outliers += 1;
        }
    }
    return stats;
}
}

i64 met_floor_div(i64 numerator, i64 denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator + denominator - 1) / denominator);
}

vector<string> met_report(const Dataset& dataset) {
    vector<string> lines;
    lines.push_back("REPORT " + dataset.ident + " rows=" + to_string(dataset.rows.size()) +
                    " cols=" + to_string(dataset.ncols));
    if (dataset.rows.empty()) {
        return lines;
    }
    for (int index = 0; index < dataset.ncols; index += 1) {
        vector<i64> values;
        for (const auto& entry : dataset.rows) {
            values.push_back(entry.second[static_cast<size_t>(index)]);
        }
        const ColumnStats stats = compute_stats(values);
        lines.push_back("COL " + to_string(index + 1) + " min=" + to_string(stats.low) +
                        " max=" + to_string(stats.high) + " mean_milli=" +
                        to_string(stats.meanMilli) + " median_milli=" +
                        to_string(stats.medianMilli) + " mad=" + to_string(stats.mad) +
                        " outliers=" + to_string(stats.outliers));
    }
    return lines;
}

}
