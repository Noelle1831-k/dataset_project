#include "common.hpp"

using namespace std;
using namespace engine;

static i64 percentile_index(i64 count, i64 percent) {
    if (count <= 0) {
        return 0;
    }
    return (count - 1) * percent / 100;
}

Stats engine::summarize(const vector<Task> &tasks) {
    Stats stats;
    stats.total = static_cast<i64>(tasks.size());
    if (tasks.empty()) {
        return stats;
    }
    vector<i64> durations;
    vector<i64> priorities;
    for (const Task &task : tasks) {
        durations.push_back(task.duration);
        priorities.push_back(task.priority);
        if (task.priority >= 80) {
            ++stats.high_priority;
        }
    }
    sort(durations.begin(), durations.end());
    sort(priorities.begin(), priorities.end());
    i64 duration_sum = 0;
    i64 priority_sum = 0;
    for (i64 value : durations) {
        duration_sum += value;
    }
    for (const Task &task : tasks) {
        priority_sum += task.priority;
    }
    stats.mean_duration = duration_sum / stats.total;
    stats.mean_priority = priority_sum / stats.total;
    stats.median_duration = durations[static_cast<size_t>(stats.total / 2)];
    if (stats.total % 2 == 0) {
        size_t middle = static_cast<size_t>(stats.total / 2);
        stats.median_duration = (durations[middle - 1] + durations[middle]) / 2;
    }
    stats.p90_priority = priorities[static_cast<size_t>(percentile_index(stats.total, 90))];
    return stats;
}

string engine::render_report(const Stats &stats) {
    ostringstream output;
    output << "REPORT total=" << stats.total
           << " mean_duration=" << stats.mean_duration
           << " median_duration=" << stats.median_duration
           << " mean_priority=" << stats.mean_priority
           << " p90_priority=" << stats.p90_priority
           << " high_priority=" << stats.high_priority;
    return output.str();
}
