#include "common.hpp"

using namespace std;
using namespace engine;

static int compare_id(const Task &left, const Task &right) {
    if (left.id < right.id) {
        return -1;
    }
    return left.id > right.id ? 1 : 0;
}

vector<Task> engine::order_tasks(vector<Task> tasks, const string &mode) {
    sort(tasks.begin(), tasks.end(), [&mode](const Task &left, const Task &right) {
        if (mode == "deadline") {
            if (left.deadline != right.deadline) {
                return left.deadline < right.deadline;
            }
            return compare_id(left, right) < 0;
        }
        if (mode == "duration") {
            if (left.duration != right.duration) {
                return left.duration < right.duration;
            }
            return compare_id(left, right) < 0;
        }
        if (mode == "id") {
            return compare_id(left, right) < 0;
        }
        if (left.priority != right.priority) {
            return left.priority > right.priority;
        }
        return compare_id(left, right) < 0;
    });
    return tasks;
}

vector<Task> engine::filter_tasks(const vector<Task> &tasks, i64 min_priority,
                                  i64 max_deadline, const string &mode, i64 limit) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (task.priority >= min_priority && task.deadline <= max_deadline) {
            selected.push_back(task);
        }
    }
    selected = order_tasks(selected, mode);
    if (static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

vector<string> engine::schedule_tasks(const vector<Task> &tasks, i64 start,
                                      i64 days, i64 capacity) {
    vector<Task> ordered = tasks;
    sort(ordered.begin(), ordered.end(), [](const Task &left, const Task &right) {
        if (left.priority != right.priority) {
            return left.priority > right.priority;
        }
        if (left.deadline != right.deadline) {
            return left.deadline < right.deadline;
        }
        if (left.duration != right.duration) {
            return left.duration < right.duration;
        }
        return compare_id(left, right) < 0;
    });
    vector<i64> used(static_cast<size_t>(days), 0);
    vector<vector<string>> plans(static_cast<size_t>(days));
    i64 placed = 0;
    i64 missed = 0;
    for (const Task &task : ordered) {
        bool found = false;
        i64 last = min(start + days - 1, task.deadline);
        for (i64 day = start; day <= last; ++day) {
            size_t slot = static_cast<size_t>(day - start);
            if (used[slot] + task.duration <= capacity) {
                used[slot] += task.duration;
                plans[slot].push_back(task.id);
                ++placed;
                found = true;
                break;
            }
        }
        if (!found) {
            ++missed;
        }
    }
    vector<string> lines;
    i64 total = 0;
    for (i64 index = 0; index < days; ++index) {
        size_t slot = static_cast<size_t>(index);
        if (plans[slot].empty()) {
            continue;
        }
        total += used[slot];
        ostringstream output;
        output << "PLAN day=" << (start + index) << " used=" << used[slot] << " tasks=";
        for (size_t position = 0; position < plans[slot].size(); ++position) {
            if (position != 0) {
                output << ",";
            }
            output << plans[slot][position];
        }
        lines.push_back(output.str());
    }
    i64 days_used = 0;
    for (i64 amount : used) {
        if (amount > 0) {
            ++days_used;
        }
    }
    i64 utilization = 0;
    if (days_used > 0) {
        utilization = total * 10000 / (days_used * capacity);
    }
    ostringstream summary;
    summary << "SUMMARY scheduled=" << placed << " unscheduled=" << missed
            << " days_used=" << days_used << " utilization=" << utilization;
    lines.push_back(summary.str());
    return lines;
}
