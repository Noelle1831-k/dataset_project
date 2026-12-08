#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace metrics {

Report calculate(const vector<Entry> &entries) {
    vector<i64> scores;
    for (const Entry &entry : entries) scores.push_back(entry.risk);
    sort(scores.begin(), scores.end());
    Report report;
    report.count = static_cast<i64>(scores.size());
    if (scores.empty()) return report;
    i64 total = 0;
    for (i64 score : scores) {
        total += score;
        if (score >= 700) report.blocked += 1;
    }
    report.mean = total / report.count;
    report.median = scores[static_cast<size_t>((report.count - 1) / 2)];
    report.min = scores.front();
    report.max = scores.back();
    report.p90 = scores[static_cast<size_t>(((report.count - 1) * 90) / 100)];
    return report;
}

string build_report(const vector<Entry> &entries) {
    Report report = calculate(entries);
    return "REPORT active=" + to_string(report.count) + " blocked=" + to_string(report.blocked)
        + " mean=" + to_string(report.mean) + " median=" + to_string(report.median)
        + " min=" + to_string(report.min) + " max=" + to_string(report.max)
        + " p90=" + to_string(report.p90);
}

}
}
