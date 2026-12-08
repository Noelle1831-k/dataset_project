#include "common.hpp"

using namespace std;
using namespace engine;

vector<Task> engine::filter_tasks(const vector<Task> &tasks, const FilterSpec &spec) {
    vector<Task> matched;
    for (const Task &task : tasks) {
        if (spec.has_category && task.category != spec.category) continue;
        if (spec.has_status && task.status != spec.status) continue;
        if (spec.has_priority && task.priority != spec.priority) continue;
        if (spec.has_priority_min && task.priority < spec.priority_min) continue;
        if (spec.has_priority_max && task.priority > spec.priority_max) continue;
        if (spec.has_window && !overlaps(task.window_start, task.window_end,
                                         spec.window_start, spec.window_end)) continue;
        if (spec.has_min_slack && task_slack(task) < spec.min_slack) continue;
        matched.push_back(task);
    }
    sort(matched.begin(), matched.end(), [](const Task &a, const Task &b) {
        bool a_none = a.slot_start < 0, b_none = b.slot_start < 0;
        if (a_none != b_none) return b_none;
        int a_start = a_none ? 0 : a.slot_start, b_start = b_none ? 0 : b.slot_start;
        if (a_start != b_start) return a_start < b_start;
        if (a.priority != b.priority) return a.priority > b.priority;
        if (a.duration != b.duration) return a.duration > b.duration;
        return a.id < b.id;
    });
    return matched;
}

vector<Task> engine::leaderboard(const vector<Task> &tasks, const string &metric,
                                 int count, const string &category, const string &status) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (!category.empty() && task.category != category) continue;
        if (!status.empty() && task.status != status) continue;
        selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [&metric](const Task &a, const Task &b) {
        if (metric == "priority") {
            if (a.priority != b.priority) return a.priority > b.priority;
            if (a.duration != b.duration) return a.duration > b.duration;
            if (task_slack(a) != task_slack(b)) return task_slack(a) < task_slack(b);
        } else if (metric == "duration") {
            if (a.duration != b.duration) return a.duration > b.duration;
            if (a.priority != b.priority) return a.priority > b.priority;
        } else if (metric == "start") {
            bool a_none = a.slot_start < 0, b_none = b.slot_start < 0;
            if (a_none != b_none) return b_none;
            int a_start = a_none ? 0 : a.slot_start, b_start = b_none ? 0 : b.slot_start;
            if (a_start != b_start) return a_start < b_start;
            if (a.priority != b.priority) return a.priority > b.priority;
        } else {
            if (task_slack(a) != task_slack(b)) return task_slack(a) < task_slack(b);
            if (a.priority != b.priority) return a.priority > b.priority;
        }
        return a.id < b.id;
    });
    if (static_cast<int>(selected.size()) > count) selected.resize(static_cast<size_t>(count));
    return selected;
}

int engine::metric_value(const Task &task, const string &metric) {
    if (metric == "priority") return task.priority;
    if (metric == "duration") return task.duration;
    if (metric == "start") return task.slot_start;
    return task_slack(task);
}
