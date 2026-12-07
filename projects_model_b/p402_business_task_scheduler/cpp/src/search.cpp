#include "common.hpp"

namespace engine {

std::string taskLine(const Task &task) {
    return "TASK id=" + task.id + " owner=" + task.owner +
           " priority=" + std::to_string(task.priority) +
           " due=" + std::to_string(task.due) +
           " effort=" + std::to_string(task.effort) +
           " progress=" + std::to_string(task.progress) +
           " status=" + task.statusName();
}

LinesResult filterTasks(const Registry &registry,
                        const std::map<std::string, std::string> &values) {
    const std::vector<std::string> allowed = {"owner", "status", "min_priority", "due_before"};
    if (requireKeys(values, {}, allowed) != Status::Ok) {
        return {Status::BadArg, {}};
    }
    bool hasOwner = values.count("owner") != 0;
    bool hasStatus = values.count("status") != 0;
    std::string owner;
    std::string status;
    if (hasOwner && !parseOwner(values.at("owner"), owner)) {
        return {Status::Range, {}};
    }
    if (hasStatus && !parseStatus(values.at("status"), status)) {
        return {Status::Range, {}};
    }
    i64 minPriority = 1;
    i64 dueBefore = 365;
    if (values.count("min_priority") &&
        !parseInteger(values.at("min_priority"), 1, 5, minPriority)) {
        return {Status::Range, {}};
    }
    if (values.count("due_before") &&
        !parseInteger(values.at("due_before"), 1, 365, dueBefore)) {
        return {Status::Range, {}};
    }
    std::vector<Task> matches;
    for (const Task &task : registry.all()) {
        if (hasOwner && task.owner != owner) continue;
        if (hasStatus && task.statusName() != status) continue;
        if (task.priority < minPriority) continue;
        if (task.due > dueBefore) continue;
        matches.push_back(task);
    }
    std::sort(matches.begin(), matches.end(), [](const Task &left, const Task &right) {
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.due != right.due) return left.due < right.due;
        return left.id < right.id;
    });
    LinesResult result;
    result.lines.push_back("FILTER count=" + std::to_string(matches.size()));
    for (const Task &task : matches) {
        result.lines.push_back(taskLine(task));
    }
    return result;
}

}  // namespace engine
