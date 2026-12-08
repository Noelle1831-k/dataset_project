#include "common.hpp"

using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(Registry& registry,
                                     const OperationEngine& engine)
    : registry_(registry), engine_(engine) {}

i64 MetricsCalculator::median(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> sorted = values;
    sort(sorted.begin(), sorted.end());
    size_t middle = sorted.size() / 2;
    if (sorted.size() % 2 == 1) {
        return sorted[middle];
    }
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

i64 MetricsCalculator::percentile90(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> sorted = values;
    sort(sorted.begin(), sorted.end());
    i64 count = static_cast<i64>(sorted.size());
    i64 index = (90 * count - 1) / 100;
    return sorted[static_cast<size_t>(index)];
}

vector<string> MetricsCalculator::report() const {
    vector<Stroke> rows = registry_.values();
    i64 total = static_cast<i64>(rows.size());
    i64 opacityTotal = 0;
    i64 sizeTotal = 0;
    i64 minSize = 0;
    i64 maxSize = 0;
    vector<i64> opacities;
    vector<i64> sizes;
    for (const Stroke& row : rows) {
        opacityTotal += row.opacity;
        sizeTotal += row.size;
        opacities.push_back(row.opacity);
        sizes.push_back(row.size);
    }
    if (!sizes.empty()) {
        minSize = *min_element(sizes.begin(), sizes.end());
        maxSize = *max_element(sizes.begin(), sizes.end());
    }
    i64 mean = total > 0 ? opacityTotal / total : 0;
    Alerts alerts = engine_.alert_counts();
    map<string, i64> brushCounts = registry_.count_by_brush();
    vector<string> lines = {
        "REPORT total=" + to_string(total),
        "OPACITY mean=" + to_string(mean) + " median="
            + to_string(median(opacities)) + " p90="
            + to_string(percentile90(opacities)),
        "OPACITY low=" + to_string(alerts.low) + " high="
            + to_string(alerts.high),
        "SIZE total=" + to_string(sizeTotal) + " min=" + to_string(minSize)
            + " max=" + to_string(maxSize),
        "ALERT oversize=" + to_string(alerts.oversize),
    };
    string breakdown;
    for (const string& brush : brushes()) {
        if (!breakdown.empty()) {
            breakdown += " ";
        }
        breakdown += brush + "=" + to_string(brushCounts[brush]);
    }
    lines.push_back("BRUSH " + breakdown);
    return lines;
}
