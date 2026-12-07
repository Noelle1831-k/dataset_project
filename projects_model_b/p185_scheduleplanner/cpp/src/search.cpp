#include "common.hpp"

namespace engine {

static bool has_key(const Args &args, const std::string &key) {
    return args.find(key) != args.end();
}

static bool matches(const Task &task, const Args &args) {
    if (has_key(args, "id") && task.task_id != args.at("id")) {
        return false;
    }
    if (has_key(args, "priority") &&
        task.priority != decode_int(args, "priority").value()) {
        return false;
    }
    if (has_key(args, "category") && task.category != args.at("category")) {
        return false;
    }
    if (has_key(args, "min_effort") &&
        task.effort < decode_int(args, "min_effort").value()) {
        return false;
    }
    if (has_key(args, "max_effort") &&
        task.effort > decode_int(args, "max_effort").value()) {
        return false;
    }
    if (has_key(args, "min_deadline") &&
        task.deadline < decode_int(args, "min_deadline").value()) {
        return false;
    }
    if (has_key(args, "max_deadline") &&
        task.deadline > decode_int(args, "max_deadline").value()) {
        return false;
    }
    return true;
}

static i64 sort_value(const Task &task, const std::string &field) {
    if (field == "score") {
        return task_score(task);
    }
    if (field == "priority") {
        return task.priority;
    }
    if (field == "effort") {
        return task.effort;
    }
    return task.deadline;
}

std::vector<Task> filter_tasks(const std::vector<Task> &tasks, const Args &args) {
    require_keys(args, {"id", "priority", "category", "min_effort", "max_effort",
                        "min_deadline", "max_deadline", "sort", "order", "limit"}, {});
    std::string field = has_key(args, "sort") ? args.at("sort") : "id";
    std::string order = has_key(args, "order") ? args.at("order") : "asc";
    if (field != "score" && field != "id" && field != "priority" &&
        field != "effort" && field != "deadline") {
        throw ProtocolError(Status::Domain);
    }
    if (order != "asc" && order != "desc") {
        throw ProtocolError(Status::Domain);
    }
    i64 limit = 100;
    if (has_key(args, "limit")) {
        limit = decode_int(args, "limit").value();
        if (limit < 1 || limit > 100) {
            throw ProtocolError(Status::Domain);
        }
    }
    std::vector<Task> selected;
    for (const Task &task : tasks) {
        if (matches(task, args)) {
            selected.push_back(task);
        }
    }
    std::stable_sort(selected.begin(), selected.end(), [](const Task &left, const Task &right) {
        return left.task_id < right.task_id;
    });
    if (field == "id") {
        bool descending = order == "desc";
        std::stable_sort(selected.begin(), selected.end(),
                         [descending](const Task &left, const Task &right) {
            return descending ? right.task_id < left.task_id : left.task_id < right.task_id;
        });
    } else {
        bool descending = order == "desc";
        std::stable_sort(selected.begin(), selected.end(),
                         [field, descending](const Task &left, const Task &right) {
            i64 a = sort_value(left, field);
            i64 b = sort_value(right, field);
            if (a == b) {
                return false;
            }
            return descending ? b < a : a < b;
        });
    }
    if (static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<std::size_t>(limit));
    }
    return selected;
}

std::vector<Task> leaderboard(const std::vector<Task> &tasks, i64 k) {
    std::vector<Task> ranked = tasks;
    std::stable_sort(ranked.begin(), ranked.end(), [](const Task &left, const Task &right) {
        return left.task_id < right.task_id;
    });
    std::stable_sort(ranked.begin(), ranked.end(), [](const Task &left, const Task &right) {
        return task_score(left) > task_score(right);
    });
    if (static_cast<i64>(ranked.size()) > k) {
        ranked.resize(static_cast<std::size_t>(k));
    }
    return ranked;
}

} // namespace engine
