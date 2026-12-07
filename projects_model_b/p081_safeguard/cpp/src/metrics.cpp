#include "common.hpp"

using namespace std;

namespace engine {

namespace {

constexpr i64 VERDICT_FAIL_AT = 5000;
constexpr i64 VERDICT_REVIEW_AT = 2000;

}  // namespace

ScanProfile scanProfile(const Device &device, i64 depth) {
    ScanProfile profile;
    profile.exposure = (device.risk * depth) / 3;
    profile.coverage = clampValue(100 - depth * 20 - device.threats * 5, 0, 100);
    if (profile.exposure >= VERDICT_FAIL_AT) {
        profile.verdict = "FAIL";
    } else if (profile.exposure >= VERDICT_REVIEW_AT) {
        profile.verdict = "REVIEW";
    } else {
        profile.verdict = "PASS";
    }
    return profile;
}

MetricsReport evaluateMetrics(const vector<Device> &devices) {
    MetricsReport report;
    report.count = static_cast<i64>(devices.size());
    for (const Device &device : devices) {
        report.threats += device.threats;
        report.blocked += device.blocked;
    }
    if (report.count == 0) {
        return report;
    }
    vector<i64> risks;
    i64 total = 0;
    for (const Device &device : devices) {
        total += device.risk;
        risks.push_back(device.risk);
    }
    std::sort(risks.begin(), risks.end());
    report.mean = total / report.count;
    report.median = risks[static_cast<size_t>((report.count - 1) / 2)];
    report.maxRisk = risks.back();
    i64 index = ((report.count - 1) * 90) / 100;
    report.p90 = risks[static_cast<size_t>(index)];
    return report;
}

vector<string> renderReport(const MetricsReport &report) {
    if (report.count == 0) {
        return vector<string>{"REPORT EMPTY"};
    }
    return vector<string>{
        "REPORT count=" + to_string(report.count) + " blocked=" + to_string(report.blocked) +
            " threats=" + to_string(report.threats),
        "REPORT mean=" + to_string(report.mean) + " median=" + to_string(report.median) +
            " max=" + to_string(report.maxRisk) + " p90=" + to_string(report.p90),
    };
}

}  // namespace engine
