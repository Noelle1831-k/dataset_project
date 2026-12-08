#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 medianOf(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentileOf(vector<i64> values, i64 percent) {
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) * static_cast<size_t>(percent) / 100;
    return values[index];
}
}  // namespace

vector<string> engine::computeReport(Registry &registry) {
    Totals totals = registry.totals();
    size_t count = registry.count();
    i64 remaining = registry.budget() - totals.used;
    i64 utilization = totals.used * 10000 / registry.budget();
    vector<i64> scores;
    vector<i64> priorities;
    for (const Task &task : registry.all()) {
        scores.push_back(task.score());
        priorities.push_back(task.priority);
    }
    i64 average = scores.empty() ? 0 :
        accumulate(scores.begin(), scores.end(), static_cast<i64>(0)) /
        static_cast<i64>(count);
    i64 median = scores.empty() ? 0 : medianOf(scores);
    i64 p90 = scores.empty() ? 0 : percentileOf(scores, 90);
    i64 maximum = scores.empty() ? 0 : *max_element(scores.begin(), scores.end());
    i64 priorityMedian = medianOf(priorities);
    vector<string> lines;
    lines.push_back("OK REPORT tasks=" + to_string(count) +
        " pending=" + to_string(totals.pending) +
        " active=" + to_string(totals.active) +
        " done=" + to_string(totals.done));
    lines.push_back("STAT planned=" + to_string(totals.planned) +
        " used=" + to_string(totals.used) +
        " remaining=" + to_string(remaining) +
        " utilization_bp=" + to_string(utilization));
    lines.push_back("SCORE avg=" + to_string(average) +
        " median=" + to_string(median) +
        " p90=" + to_string(p90) +
        " max=" + to_string(maximum) +
        " priority_median=" + to_string(priorityMedian));
    return lines;
}
