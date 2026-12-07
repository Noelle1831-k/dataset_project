#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 median_priority(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t rank = static_cast<size_t>((9 * static_cast<i64>(values.size()) + 9) / 10);
    return values[rank - 1];
}

}  // namespace

string engine::met_report(const vector<Task> &tasks) {
    i64 total = static_cast<i64>(tasks.size());
    i64 pending = 0;
    i64 active = 0;
    i64 done = 0;
    i64 scheduled = 0;
    i64 sched_minutes = 0;
    i64 priority_sum = 0;
    i64 duration_sum = 0;
    vector<i64> priorities;
    for (const Task &task : tasks) {
        pending += task.status == "PENDING" ? 1 : 0;
        active += task.status == "ACTIVE" ? 1 : 0;
        done += task.status == "DONE" ? 1 : 0;
        scheduled += dom_scheduled(task) ? 1 : 0;
        sched_minutes += dom_scheduled(task) ? task.duration : 0;
        priority_sum += task.priority;
        duration_sum += task.duration;
        priorities.push_back(task.priority);
    }
    const i64 completion_bp = total == 0 ? 0 : done * 10000 / total;
    const i64 utilization_bp = sched_minutes * 10000 / DAY_MINUTES;
    const i64 mean_priority = total == 0 ? 0 : priority_sum / total;
    const i64 mean_duration = total == 0 ? 0 : duration_sum / total;
    return "REPORT total=" + to_string(total) + " pending=" + to_string(pending) +
           " active=" + to_string(active) + " done=" + to_string(done) +
           " scheduled=" + to_string(scheduled) + " sched_minutes=" + to_string(sched_minutes) +
           " completion_bp=" + to_string(completion_bp) +
           " median_priority=" + to_string(median_priority(priorities)) +
           " mean_priority=" + to_string(mean_priority) +
           " p90_priority=" + to_string(percentile90(priorities)) +
           " mean_duration=" + to_string(mean_duration) +
           " utilization_bp=" + to_string(utilization_bp);
}
