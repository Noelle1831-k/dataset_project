#include "common.hpp"

#include <cstdio>

using namespace std;

namespace engine {

i64 mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    if (size % 2 == 1) {
        return ordered[size / 2];
    }
    return (ordered[size / 2 - 1] + ordered[size / 2]) / 2;
}

i64 percentile(const vector<i64> &values, i64 pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 index = (pct * static_cast<i64>(ordered.size() - 1)) / 100;
    return ordered[static_cast<size_t>(index)];
}

string renderRows(const vector<Gradient> &rows) {
    string out = "OK FILTER count=" + std::to_string(rows.size());
    for (const Gradient &gradient : rows) {
        out += "\nROW " + gradient.describe();
    }
    return out;
}

string renderStats(const vector<Gradient> &rows) {
    vector<i64> stops;
    vector<i64> opacity;
    i64 total = 0;
    for (const Gradient &gradient : rows) {
        i64 count = static_cast<i64>(gradient.stops.size());
        stops.push_back(count);
        opacity.push_back(gradient.opacity);
        total += count;
    }
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "OK STATS count=%lld stops_total=%lld stops_mean=%lld stops_median=%lld "
             "stops_p90=%lld opacity_mean=%lld",
             static_cast<long long>(rows.size()), static_cast<long long>(total),
             static_cast<long long>(mean(stops)), static_cast<long long>(median(stops)),
             static_cast<long long>(percentile(stops, 90)),
             static_cast<long long>(mean(opacity)));
    return string(buffer);
}

}  // namespace engine
