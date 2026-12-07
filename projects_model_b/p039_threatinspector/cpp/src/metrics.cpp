#include "common.hpp"

using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(const Registry &registry)
    : registry_(registry) {}

vector<i64> MetricsCalculator::scores() const {
    vector<i64> values;
    for (const ThreatRecord &record : registry_.ordered()) {
        values.push_back(record.score);
    }
    sort(values.begin(), values.end());
    return values;
}

i64 MetricsCalculator::mean(const vector<i64> &values) const {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median(const vector<i64> &values) const {
    if (values.empty()) return 0;
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 MetricsCalculator::percentile90(const vector<i64> &values) const {
    if (values.empty()) return 0;
    const i64 count = static_cast<i64>(values.size());
    i64 index = (90 * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[static_cast<size_t>(index)];
}

vector<string> MetricsCalculator::render() const {
    const vector<i64> values = scores();
    const i64 count = static_cast<i64>(values.size());
    const i64 minimum = values.empty() ? 0 : values.front();
    const i64 maximum = values.empty() ? 0 : values.back();
    ostringstream summary;
    summary << "REPORT count=" << count
            << " mean_score=" << mean(values)
            << " median_score=" << median(values)
            << " p90_score=" << percentile90(values)
            << " min_score=" << minimum
            << " max_score=" << maximum;

    ostringstream verdicts;
    verdicts << "VERDICT";
    for (const string &verdict : verdict_values()) {
        verdicts << " " << verdict << "=" << registry_.verdict_counts.at(verdict);
    }
    ostringstream kinds;
    kinds << "KIND";
    for (const string &kind : kind_values()) {
        kinds << " " << kind << "=" << registry_.kind_counts.at(kind);
    }
    i64 critical = 0;
    for (i64 value : values) {
        if (value >= 8000) critical += 1;
    }
    ostringstream alerts;
    alerts << "ALERT total=" << registry_.alerts << " critical=" << critical;
    return {summary.str(), verdicts.str(), kinds.str(), alerts.str()};
}
