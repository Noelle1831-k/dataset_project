#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status parse_filter(const vector<string> &pairs, Filter &filter) {
    set<string> allowed = {"status", "priority", "min_priority", "min_start",
                           "max_start"};
    set<string> statuses = {"ANY", "PENDING", "ACTIVE", "DONE"};
    set<string> seen;
    for (const string &token : pairs) {
        string key;
        string raw;
        if (!parse_pair(token, key, raw) || seen.count(key) > 0) {
            return Status::BadArg;
        }
        seen.insert(key);
        if (allowed.count(key) == 0) {
            return Status::BadField;
        }
        if (key == "status") {
            if (statuses.count(raw) == 0) {
                return Status::BadField;
            }
            filter.status = raw;
            continue;
        }
        const bool is_priority = key == "priority" || key == "min_priority";
        i64 value = 0;
        Status status = parse_uint(raw, is_priority ? MIN_PRIORITY : 0,
                                   is_priority ? MAX_PRIORITY : MAX_MINUTE,
                                   value);
        if (status != Status::Ok) {
            return status;
        }
        if (key == "priority") {
            filter.has_priority = true;
            filter.priority = value;
        } else if (key == "min_priority") {
            filter.has_min_priority = true;
            filter.min_priority = value;
        } else if (key == "min_start") {
            filter.has_min_start = true;
            filter.min_start = value;
        } else {
            filter.has_max_start = true;
            filter.max_start = value;
        }
    }
    return Status::Ok;
}

vector<Task> filter_tasks(const vector<Task> &tasks, const Filter &filter) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (filter.status != "ANY" && task_status(task) != filter.status) {
            continue;
        }
        if (filter.has_priority && task.priority != filter.priority) {
            continue;
        }
        if (filter.has_min_priority && task.priority < filter.min_priority) {
            continue;
        }
        if (filter.has_min_start && task.start < filter.min_start) {
            continue;
        }
        if (filter.has_max_start && task.start > filter.max_start) {
            continue;
        }
        selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [](const Task &left, const Task &right) {
        if (left.start != right.start) return left.start < right.start;
        if (left.priority != right.priority) return left.priority > right.priority;
        return left.id < right.id;
    });
    return selected;
}

vector<Task> rank_tasks(const vector<Task> &tasks, i64 limit) {
    vector<Task> ranked = tasks;
    sort(ranked.begin(), ranked.end(), [](const Task &left, const Task &right) {
        const i64 left_score = task_score(left);
        const i64 right_score = task_score(right);
        if (left_score != right_score) return left_score > right_score;
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.start != right.start) return left.start < right.start;
        return left.id < right.id;
    });
    if (limit < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

}  // namespace engine
