#include "common.hpp"

using namespace std;
using namespace engine;

ReportData MetricsCalculator::calculate(Repository &repo) {
    Counts counts = repo.counts();
    ReportData data;
    data.tasks = counts.total;
    data.pending = counts.pending;
    data.done = counts.done;
    data.total = counts.duration;
    vector<i64> durations;
    for (const auto &entry : repo.tasks) {
        const Task &task = entry.second;
        durations.push_back(task.duration);
        if (task.status == "pending") data.load += task.duration;
        if (task.duration > 120) data.longTasks += 1;
    }
    sort(durations.begin(), durations.end());
    data.mean = data.tasks == 0 ? 0 : data.total / data.tasks;
    if (!durations.empty()) {
        size_t middle = durations.size() / 2;
        data.median = durations.size() % 2
            ? durations[middle]
            : (durations[middle - 1] + durations[middle]) / 2;
        i64 rank = (9 * static_cast<i64>(durations.size()) + 9) / 10;
        data.p90 = durations[static_cast<size_t>(rank - 1)];
    }
    data.alert = data.load > 480 ? "high" : "normal";
    return data;
}

string MetricsCalculator::render(const ReportData &data) {
    return "REPORT tasks=" + to_string(data.tasks) +
           " pending=" + to_string(data.pending) +
           " done=" + to_string(data.done) +
           " total=" + to_string(data.total) +
           " mean=" + to_string(data.mean) +
           " median=" + to_string(data.median) +
           " p90=" + to_string(data.p90) +
           " long=" + to_string(data.longTasks) +
           " load=" + to_string(data.load) +
           " alert=" + data.alert;
}
