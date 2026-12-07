#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

int median_of(const vector<int>& sorted_values) {
    int count = static_cast<int>(sorted_values.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return sorted_values[static_cast<size_t>(middle)];
    }
    i64 total = static_cast<i64>(sorted_values[static_cast<size_t>(middle - 1)]) +
                sorted_values[static_cast<size_t>(middle)];
    return static_cast<int>(total / 2);
}

}  // namespace

Metrics compute_metrics(const vector<Record>& records) {
    Metrics metrics;
    metrics.total = static_cast<int>(records.size());
    vector<int> confidences;
    i64 totalConfidence = 0;
    for (const Record& record : records) {
        confidences.push_back(record.confidence);
        totalConfidence += record.confidence;
        metrics.totalRisk += risk_score(record);
        metrics.maxRisk = max(metrics.maxRisk, risk_score(record));
        if (record.status == "OPEN") ++metrics.open;
        if (record.status == "INVESTIGATING") ++metrics.investigating;
        if (record.status == "MITIGATED") ++metrics.mitigated;
        if (record.status == "CLOSED") ++metrics.closed;
    }
    sort(confidences.begin(), confidences.end());
    metrics.avgConfidence = metrics.total == 0 ? 0 :
        static_cast<int>(totalConfidence / metrics.total);
    metrics.medianConfidence = median_of(confidences);
    if (metrics.total != 0) {
        int index = static_cast<int>((90 * (metrics.total - 1)) / 100);
        metrics.p90Confidence = confidences[static_cast<size_t>(index)];
    }
    return metrics;
}

string format_summary(const Metrics& metrics) {
    return "REPORT total=" + to_string(metrics.total) +
           " open=" + to_string(metrics.open) +
           " investigating=" + to_string(metrics.investigating) +
           " mitigated=" + to_string(metrics.mitigated) +
           " closed=" + to_string(metrics.closed) +
           " avg_confidence=" + to_string(metrics.avgConfidence) +
           " median_confidence=" + to_string(metrics.medianConfidence) +
           " p90_confidence=" + to_string(metrics.p90Confidence) +
           " total_risk=" + to_string(metrics.totalRisk) +
           " max_risk=" + to_string(metrics.maxRisk);
}

string format_threat(const Record& record) {
    return "THREAT id=" + record.id + " severity=" + to_string(record.severity) +
           " confidence=" + to_string(record.confidence) +
           " status=" + record.status + " source=" + record.source +
           " host=" + record.host + " risk=" + to_string(risk_score(record));
}

}  // namespace engine
