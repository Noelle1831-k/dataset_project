#include "common.hpp"

using namespace std;
using namespace engine;

i64 MetricsCalculator::median(const vector<i64> &ordered) const {
    size_t count = ordered.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 MetricsCalculator::p90(const vector<i64> &ordered) const {
    if (ordered.empty()) {
        return 0;
    }
    size_t index = (ordered.size() - 1) * 90 / 100;
    return ordered[index];
}

void MetricsCalculator::count_buckets(const vector<FileRecord> &records,
                                      Summary &summary) const {
    for (const FileRecord &record : records) {
        if (record.heat == HEAT_CRITICAL) {
            ++summary.critical;
        } else if (record.heat == HEAT_LOW) {
            ++summary.low;
        } else if (record.heat == HEAT_MODERATE) {
            ++summary.moderate;
        } else {
            ++summary.high;
        }
    }
}

Summary MetricsCalculator::summarize(const vector<FileRecord> &records) const {
    Summary summary;
    vector<i64> values;
    values.reserve(records.size());
    summary.files = static_cast<i64>(records.size());
    for (const FileRecord &record : records) {
        summary.lines += record.total;
        summary.covered += record.covered;
        values.push_back(record.bps);
    }
    if (summary.lines > 0) {
        summary.coverage_bps = summary.covered * BPS_SCALE / summary.lines;
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    if (!values.empty()) {
        summary.mean_bps = total / static_cast<i64>(values.size());
    }
    summary.median_bps = median(values);
    summary.p90_bps = p90(values);
    count_buckets(records, summary);
    return summary;
}

string engine::report_line(const Summary &summary) {
    return "REPORT files=" + to_string(summary.files) +
           " lines=" + to_string(summary.lines) +
           " covered=" + to_string(summary.covered) +
           " coverage_bps=" + to_string(summary.coverage_bps) +
           " mean_bps=" + to_string(summary.mean_bps) +
           " median_bps=" + to_string(summary.median_bps) +
           " p90_bps=" + to_string(summary.p90_bps) +
           " critical=" + to_string(summary.critical) +
           " low=" + to_string(summary.low) +
           " moderate=" + to_string(summary.moderate) +
           " high=" + to_string(summary.high);
}
