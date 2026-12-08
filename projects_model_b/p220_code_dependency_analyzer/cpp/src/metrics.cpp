#include "common.hpp"

using namespace std;

namespace engine {

static string joinParts(const string& prefix, const vector<string>& parts) {
    string out = prefix;
    for (size_t i = 0; i < parts.size(); i += 1) {
        if (i > 0) out += " ";
        out += parts[i];
    }
    return out;
}

string renderOk(const vector<string>& parts) {
    return joinParts("OK ", parts);
}

string renderErr(const vector<string>& parts) {
    return joinParts("ERR ", parts);
}

string renderHead(const string& head) {
    return "OK " + head;
}

vector<i64> collectLoc(const Registry& registry) {
    vector<i64> values;
    values.reserve(registry.nodes.size());
    for (const auto& entry : registry.nodes) {
        values.push_back(entry.second.loc);
    }
    return values;
}

i64 meanScaled(i64 total, i64 count) {
    if (count <= 0) return 0;
    return (total * 100) / count;
}

i64 medianLoc(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    return values[values.size() / 2];
}

i64 percentileLoc(vector<i64> values, i64 pct) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 size = static_cast<i64>(values.size());
    i64 idx = (pct * size + 99) / 100 - 1;
    if (idx < 0) idx = 0;
    if (idx >= size) idx = size - 1;
    return values[static_cast<size_t>(idx)];
}

i64 outlierCount(const vector<i64>& values, i64 floorMean) {
    if (floorMean <= 0) {
        i64 found = 0;
        for (i64 value : values) {
            if (value > 0) found += 1;
        }
        return found;
    }
    i64 threshold = floorMean * 2;
    i64 found = 0;
    for (i64 value : values) {
        if (value > threshold) found += 1;
    }
    return found;
}

Result metricsLines(const Registry& registry) {
    if (registry.isEmpty()) {
        return Result{false, {renderErr({"EMPTY", "METRICS"})}};
    }
    vector<i64> values = collectLoc(registry);
    i64 count = static_cast<i64>(values.size());
    i64 total = 0;
    for (i64 value : values) total += value;
    i64 floorMean = total / count;
    i64 minValue = values.empty() ? 0 : values[0];
    i64 maxValue = minValue;
    for (i64 value : values) {
        if (value < minValue) minValue = value;
        if (value > maxValue) maxValue = value;
    }
    string head = "METRICS nodes=" + to_string(count) +
                  " loc_total=" + to_string(total) +
                  " mean=" + to_string(meanScaled(total, count)) +
                  " median=" + to_string(medianLoc(values)) +
                  " p90=" + to_string(percentileLoc(values, 90)) +
                  " outliers=" + to_string(outlierCount(values, floorMean));
    string range = "LOC_RANGE min=" + to_string(minValue) +
                   " max=" + to_string(maxValue) +
                   " spread=" + to_string(maxValue - minValue);
    return Result{true, {renderHead(head), range}};
}

}  // namespace engine
