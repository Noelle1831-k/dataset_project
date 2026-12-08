#include "common.hpp"
using namespace std;
using namespace engine;

Metrics engine::computeMetrics(const vector<Task *> &tasks) {
    Metrics metrics;
    metrics.total = static_cast<i64>(tasks.size());
    vector<i64> priorities;
    i64 priorityTotal = 0;
    for (Task *task : tasks) {
        priorities.push_back(task->priority);
        priorityTotal += task->priority;
        metrics.duration += task->duration;
        if (task->status == "PENDING") {
            metrics.pending += 1;
        }
    }
    metrics.planned = metrics.total - metrics.pending;
    if (metrics.total > 0) {
        sort(priorities.begin(), priorities.end());
        metrics.average = priorityTotal / metrics.total;
        metrics.median = priorities[(metrics.total - 1) / 2];
        i64 rank = (90 * metrics.total + 99) / 100;
        metrics.p90 = priorities[rank - 1];
    }
    return metrics;
}

vector<string> engine::reportLines(const vector<Task *> &tasks) {
    Metrics metrics = computeMetrics(tasks);
    return {
        "REPORT total=" + to_string(metrics.total) +
            " pending=" + to_string(metrics.pending) +
            " planned=" + to_string(metrics.planned),
        "DURATION total=" + to_string(metrics.duration),
        "PRIORITY avg=" + to_string(metrics.average) +
            " median=" + to_string(metrics.median) +
            " p90=" + to_string(metrics.p90)
    };
}
