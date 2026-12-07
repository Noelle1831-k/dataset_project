#include "common.hpp"

namespace engine {

std::string Task::statusName() const {
    if (progress == 0) {
        return "PENDING";
    }
    if (progress >= 100) {
        return "DONE";
    }
    return "ACTIVE";
}

bool Task::invariants() const {
    if (id.empty() || id.size() > 16 || owner.empty() || owner.size() > 12) {
        return false;
    }
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY) return false;
    if (effort < MIN_EFFORT || effort > MAX_EFFORT) return false;
    if (due < MIN_DUE || due > MAX_DUE) return false;
    return progress >= 0 && progress <= 100;
}

Task makeTask(const std::string &id, const std::string &owner, int priority,
              int effort, int due) {
    Task task;
    task.id = id;
    task.owner = owner;
    task.priority = priority;
    task.effort = effort;
    task.due = due;
    task.progress = 0;
    if (!task.invariants()) {
        task.id.clear();
    }
    return task;
}

bool validChanges(const std::map<std::string, i64> &changes) {
    if (changes.empty()) {
        return false;
    }
    for (const auto &entry : changes) {
        if (entry.first != "priority" && entry.first != "effort" &&
            entry.first != "due" && entry.first != "progress") {
            return false;
        }
    }
    return true;
}

bool updateFields(const Task &task, const std::map<std::string, i64> &changes, Task &out) {
    Task candidate = task;
    if (changes.count("priority")) candidate.priority = static_cast<int>(changes.at("priority"));
    if (changes.count("effort")) candidate.effort = static_cast<int>(changes.at("effort"));
    if (changes.count("due")) candidate.due = static_cast<int>(changes.at("due"));
    if (changes.count("progress")) candidate.progress = static_cast<int>(changes.at("progress"));
    if (!candidate.invariants()) {
        return false;
    }
    out = candidate;
    return true;
}

}  // namespace engine
