#include "common.hpp"

using namespace std;
using namespace engine;

string engine::metRouteLine(const Route &route) {
    return "ROUTE id=" + route.rid + " mode=" + route.mode +
           " dist=" + to_string(route.dist_m) + " dur=" + to_string(route.dur_min) +
           " cost=" + to_string(route.cost_cents) +
           " score=" + to_string(domEfficiency(route));
}

i64 engine::metMean(const vector<i64> &scores) {
    if (scores.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    return total / static_cast<i64>(scores.size());
}

i64 engine::metMedian(vector<i64> scores) {
    if (scores.empty()) {
        return 0;
    }
    sort(scores.begin(), scores.end());
    size_t size = scores.size();
    size_t middle = size / 2;
    if (size % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

i64 engine::metPercentile(vector<i64> scores, i64 pct) {
    if (scores.empty()) {
        return 0;
    }
    sort(scores.begin(), scores.end());
    i64 span = static_cast<i64>(scores.size()) - 1;
    i64 index = (span * pct) / 100;
    return scores[static_cast<size_t>(index)];
}

void engine::metReport(const Registry &reg, vector<string> &lines) {
    vector<Route> rows = regOrdered(reg);
    vector<i64> scores;
    scores.reserve(rows.size());
    for (const Route &route : rows) {
        scores.push_back(domEfficiency(route));
    }
    i64 dist = 0;
    i64 dur = 0;
    i64 cost = 0;
    regTotals(reg, dist, dur, cost);
    lines.push_back("REPORT count=" + to_string(static_cast<i64>(rows.size())) +
                    " dist=" + to_string(dist) + " dur=" + to_string(dur) +
                    " cost=" + to_string(cost) + " mean=" + to_string(metMean(scores)) +
                    " median=" + to_string(metMedian(scores)) +
                    " p90=" + to_string(metPercentile(scores, 90)));
    string summary = "MODES";
    for (const string &mode : domModes()) {
        summary += " " + mode + "=" + to_string(regModeCount(reg, mode));
    }
    lines.push_back(summary);
}

void engine::metInspect(const Registry &reg, const string &rid, vector<string> &lines) {
    const Route *route = regFind(reg, rid);
    if (route == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return;
    }
    lines.push_back(metRouteLine(*route));
}
