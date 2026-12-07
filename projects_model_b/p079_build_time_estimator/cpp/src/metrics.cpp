#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 nearest_rank(const vector<i64> &values, i64 percent) {
    const i64 count = static_cast<i64>(values.size());
    i64 rank = (percent * count + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[static_cast<size_t>(index)];
}

}  // namespace

ReportStats met_calculate(const vector<Project> &projects) {
    vector<i64> totals;
    totals.reserve(projects.size());
    for (const Project &project : projects) {
        totals.push_back(dom_estimate(project).total);
    }
    sort(totals.begin(), totals.end());
    ReportStats stats;
    stats.count = static_cast<i64>(totals.size());
    if (stats.count == 0) {
        return stats;
    }
    for (i64 value : totals) {
        stats.total += value;
    }
    stats.mean = stats.total / stats.count;
    stats.median = totals[static_cast<size_t>((stats.count - 1) / 2)];
    stats.p90 = nearest_rank(totals, 90);
    for (i64 value : totals) {
        if (dom_status_for(value) == "SLOW") {
            ++stats.slow;
        }
    }
    return stats;
}

vector<string> met_report_lines(const vector<Project> &projects) {
    const ReportStats stats = met_calculate(projects);
    vector<string> lines;
    lines.push_back("OK REPORT count=" + to_string(stats.count) +
                    " total=" + to_string(stats.total) +
                    " mean=" + to_string(stats.mean) +
                    " median=" + to_string(stats.median) +
                    " p90=" + to_string(stats.p90) +
                    " slow=" + to_string(stats.slow));
    return lines;
}

}  // namespace engine
