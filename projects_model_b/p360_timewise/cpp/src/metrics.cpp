#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr i64 kMaxBps = 10000;
}

i64 engine::median_priority(const vector<int>& values) {
    if (values.empty()) return 0;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t size = ordered.size();
    if (size % 2 == 1) return ordered[size / 2];
    return static_cast<i64>(ordered[size / 2 - 1] + ordered[size / 2]) / 2;
}

i64 engine::percentile_90(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t rank = static_cast<size_t>((9 * ordered.size() + 9) / 10);
    return ordered[rank - 1];
}

string engine::render_report(const TaskRegistry& registry) {
    const vector<Task> tasks = registry.all();
    const Counts counts = registry.counts();
    const Totals totals = registry.totals();
    vector<int> priorities;
    vector<i64> estimates;
    i64 priority_sum = 0;
    for (const Task& task : tasks) {
        priorities.push_back(task.priority);
        estimates.push_back(task.estimate);
        priority_sum += task.priority;
    }
    const i64 completion = totals.estimate == 0
        ? 0 : min(kMaxBps, totals.spent * kMaxBps / totals.estimate);
    const i64 average = tasks.empty() ? 0 : priority_sum * kMaxBps / static_cast<i64>(tasks.size());
    return "OK REPORT tasks=" + to_string(tasks.size()) +
        " open=" + to_string(counts.open) + " active=" + to_string(counts.active) +
        " done=" + to_string(counts.done) + " estimate=" + to_string(totals.estimate) +
        " spent=" + to_string(totals.spent) + " completion_bps=" + to_string(completion) +
        " avg_priority_bps=" + to_string(average) +
        " median_priority=" + to_string(median_priority(priorities)) +
        " p90_estimate=" + to_string(percentile_90(estimates));
}

string engine::render_task(const Task& task) {
    return "TASK id=" + task.id + " title=" + task.title +
        " priority=" + to_string(task.priority) + " estimate=" + to_string(task.estimate) +
        " spent=" + to_string(task.spent) +
        " progress_bps=" + to_string(task.progress_bps()) + " status=" + task.status();
}
