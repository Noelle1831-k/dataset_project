#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 percentile(const vector<i64> &values, i64 percent) {
    i64 count = static_cast<i64>(values.size());
    if (count == 0) { return 0; }
    i64 index = (percent * count + 99) / 100 - 1;
    if (index < 0) { index = 0; }
    if (index >= count) { index = count - 1; }
    return values[static_cast<size_t>(index)];
}

}  // namespace

bool engine::analyze(const Series &series, Stats &stats) {
    vector<i64> values = valuesOf(series);
    i64 count = static_cast<i64>(values.size());
    if (count == 0) { return false; }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : values) { total += value; }
    stats.valid = true;
    stats.count = count;
    stats.minimum = ordered.front();
    stats.maximum = ordered.back();
    stats.mean = signedDiv(total, count);
    i64 middle = count / 2;
    if (count % 2 == 1) {
        stats.median = ordered[static_cast<size_t>(middle)];
    } else {
        stats.median = signedDiv(
            ordered[static_cast<size_t>(middle - 1)]
            + ordered[static_cast<size_t>(middle)], 2);
    }
    stats.p25 = percentile(ordered, 25);
    stats.p75 = percentile(ordered, 75);
    stats.first_period = series.points.front().first;
    stats.first_value = series.points.front().second;
    stats.last_period = series.points.back().first;
    stats.last_value = series.points.back().second;
    stats.delta = stats.last_value - stats.first_value;
    return true;
}

string engine::renderReport(const Series &series) {
    Stats stats;
    if (!analyze(series, stats)) { return "ERR EMPTY"; }
    return "OK REPORT id=" + series.ident + " count=" + to_string(stats.count)
        + " min=" + to_string(stats.minimum) + " max=" + to_string(stats.maximum)
        + " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
        + " p25=" + to_string(stats.p25) + " p75=" + to_string(stats.p75)
        + " first=" + to_string(stats.first_period) + ":"
        + to_string(stats.first_value) + " last=" + to_string(stats.last_period)
        + ":" + to_string(stats.last_value) + " delta=" + to_string(stats.delta);
}
