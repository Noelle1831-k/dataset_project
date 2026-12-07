#include "common.hpp"
using namespace std;

namespace engine {

int met_percentile(const vector<int>& values, int percent) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>(((values.size() - 1) * static_cast<size_t>(percent)) / 100);
    return values[index];
}

Summary met_summarize(const Scale& scale) {
    Summary summary;
    vector<int> values;
    for (const auto& entry : scale.pitches) {
        values.push_back(entry.first);
    }
    summary.count = static_cast<int>(values.size());
    if (values.empty()) {
        return summary;
    }
    i64 total = 0;
    for (int value : values) {
        total += value;
    }
    summary.minPitch = values.front();
    summary.maxPitch = values.back();
    summary.span = dom_scale_span(scale);
    summary.mean = static_cast<int>(total / summary.count);
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        summary.medianX2 = values[middle] * 2;
    } else {
        summary.medianX2 = values[middle - 1] + values[middle];
    }
    for (int value : values) {
        int distance = value * 2 - summary.medianX2;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > 24) {
            ++summary.outliers;
        }
    }
    map<string, int> labels;
    for (const auto& entry : scale.pitches) {
        labels[entry.second] += 1;
    }
    summary.distinct = static_cast<int>(labels.size());
    summary.p25 = met_percentile(values, 25);
    summary.p75 = met_percentile(values, 75);
    return summary;
}

string met_report_line(const Scale& scale) {
    Summary stats = met_summarize(scale);
    return "REPORT id=" + scale.sid
        + " count=" + to_string(stats.count)
        + " distinct=" + to_string(stats.distinct)
        + " min=" + to_string(stats.minPitch)
        + " max=" + to_string(stats.maxPitch)
        + " span=" + to_string(stats.span)
        + " mean=" + to_string(stats.mean)
        + " median_x2=" + to_string(stats.medianX2)
        + " p25=" + to_string(stats.p25)
        + " p75=" + to_string(stats.p75)
        + " outliers=" + to_string(stats.outliers);
}

string met_inspect_line(const Scale& scale) {
    string pitches;
    size_t index = 0;
    for (const auto& entry : scale.pitches) {
        if (index != 0) {
            pitches += ",";
        }
        pitches += to_string(entry.first);
        ++index;
    }
    return "INSPECT id=" + scale.sid
        + " name=" + scale.name
        + " root=" + to_string(scale.root)
        + " octaves=" + to_string(scale.octaves)
        + " count=" + to_string(scale.pitches.size())
        + " pitches=" + pitches;
}
}  // namespace engine
