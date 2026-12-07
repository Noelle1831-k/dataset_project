#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::decode_filter(const FieldMap &fields, Query &query) {
    const vector<string> allowed = {"status", "priority", "sort", "order", "top"};
    if (unknown_keys(fields, allowed)) {
        return false;
    }
    if (fields.has("status")) {
        query.has_status = true;
        query.status = fields.get("status");
        if (query.status != "open" && query.status != "planned" && query.status != "done") {
            return false;
        }
    }
    if (fields.has("priority")) {
        query.has_priority = true;
        if (!decode_int(fields.get("priority"), 1, 5, query.priority)) {
            return false;
        }
    }
    query.sort_key = fields.get("sort", "id");
    query.order = fields.get("order", "asc");
    const vector<string> keys = {"id", "priority", "est", "deadline", "spent"};
    if (find(keys.begin(), keys.end(), query.sort_key) == keys.end() ||
        (query.order != "asc" && query.order != "desc")) {
        return false;
    }
    if (fields.has("top")) {
        query.has_top = true;
        if (!decode_int(fields.get("top"), 1, 1000, query.top)) {
            return false;
        }
    }
    return true;
}

static i64 sort_number(const Task &task, const string &key) {
    if (key == "priority") {
        return task.priority;
    }
    if (key == "est") {
        return task.est;
    }
    if (key == "deadline") {
        return task.deadline;
    }
    return task.spent;
}

vector<Task> engine::select(const vector<Task> &tasks, const Query &query) {
    vector<Task> rows;
    for (const Task &task : tasks) {
        if (query.has_status && string(status_name(task_status(task))) != query.status) {
            continue;
        }
        if (query.has_priority && task.priority != query.priority) {
            continue;
        }
        rows.push_back(task);
    }
    sort(rows.begin(), rows.end(), [&query](const Task &first, const Task &second) {
        if (query.sort_key == "id") {
            if (first.id == second.id) {
                return false;
            }
            return query.order == "desc" ? first.id > second.id : first.id < second.id;
        }
        i64 left = sort_number(first, query.sort_key);
        i64 right = sort_number(second, query.sort_key);
        if (left != right) {
            return query.order == "desc" ? left > right : left < right;
        }
        return first.id < second.id;
    });
    if (query.has_top && static_cast<i64>(rows.size()) > query.top) {
        rows.resize(static_cast<size_t>(query.top));
    }
    return rows;
}
