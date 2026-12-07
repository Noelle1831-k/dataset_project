#include "common.hpp"

namespace engine {
MetricReport evaluateMetrics(const Registry &registry) {
    MetricReport report;
    std::vector<i64> values;
    for (const Experiment &experiment : registry.all()) {
        const int state = static_cast<int>(experiment.state);
        if (state >= 0 && state < 4) report.states[state] += 1;
        if (experiment.state == ExperimentState::Removed) continue;
        report.sum += experiment.score;
        values.push_back(experiment.score);
    }
    report.visible = static_cast<int>(values.size());
    if (report.visible == 0) return report;
    std::sort(values.begin(), values.end());
    report.mean = report.sum / report.visible;
    report.median = values[(report.visible - 1) / 2];
    const int percentileIndex = (9 * report.visible + 9) / 10 - 1;
    report.p90 = values[percentileIndex];
    report.minScore = values.front();
    report.maxScore = values.back();
    if (report.mean > 0) {
        for (i64 value : values) {
            if (value > report.mean * 2) report.outliers += 1;
        }
    }
    return report;
}

std::vector<std::string> renderReport(const MetricReport &report) {
    const std::string stateLine = "STATE open=" + std::to_string(report.states[0]) +
        " active=" + std::to_string(report.states[1]) +
        " verified=" + std::to_string(report.states[2]) +
        " removed=" + std::to_string(report.states[3]);
    const std::string statLine = "STAT mean=" + std::to_string(report.mean) +
        " median=" + std::to_string(report.median) +
        " p90=" + std::to_string(report.p90) +
        " max=" + std::to_string(report.maxScore) +
        " min=" + std::to_string(report.minScore) +
        " sum=" + std::to_string(report.sum) +
        " outliers=" + std::to_string(report.outliers);
    return {"COUNT " + std::to_string(report.visible), stateLine, statLine};
}
}  // namespace engine
