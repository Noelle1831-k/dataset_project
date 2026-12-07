#include "common.hpp"

namespace engine {

bool Registry::add(const Task &task) {
    if (tasks.count(task.id)) {
        return false;
    }
    tasks[task.id] = task;
    owners[task.owner].insert(task.id);
    return true;
}

Task *Registry::find(const std::string &taskId) {
    auto found = tasks.find(taskId);
    if (found == tasks.end()) {
        return nullptr;
    }
    return &found->second;
}

const Task *Registry::find(const std::string &taskId) const {
    auto found = tasks.find(taskId);
    if (found == tasks.end()) {
        return nullptr;
    }
    return &found->second;
}

std::vector<Task> Registry::all() const {
    std::vector<Task> result;
    for (const auto &entry : tasks) {
        result.push_back(entry.second);
    }
    return result;
}

const std::set<std::string> &Registry::ownerIds(const std::string &owner) const {
    static const std::set<std::string> empty;
    auto found = owners.find(owner);
    if (found == owners.end()) {
        return empty;
    }
    return found->second;
}

std::vector<std::string> Registry::ownerNames() const {
    std::vector<std::string> names;
    for (const auto &entry : owners) {
        names.push_back(entry.first);
    }
    return names;
}

std::map<std::string, int> Registry::countStatus() const {
    std::map<std::string, int> counts = {{"PENDING", 0}, {"ACTIVE", 0}, {"DONE", 0}};
    for (const auto &entry : tasks) {
        counts[entry.second.statusName()] += 1;
    }
    return counts;
}

State Registry::snapshot() const {
    State state;
    for (const auto &entry : tasks) {
        const Task &task = entry.second;
        state[task.id] = TaskSnapshot{task.id, task.owner, task.priority, task.effort, task.due, task.progress};
    }
    return state;
}

void Registry::restore(const State &state) {
    tasks.clear();
    owners.clear();
    for (const auto &entry : state) {
        const TaskSnapshot &saved = entry.second;
        Task task{saved.id, saved.owner, saved.priority, saved.effort, saved.due, saved.progress};
        add(task);
    }
}

void Registry::reindex(const std::string &taskId, const std::string &oldOwner) {
    auto old = owners.find(oldOwner);
    if (old != owners.end()) {
        old->second.erase(taskId);
        if (old->second.empty()) {
            owners.erase(old);
        }
    }
    Task *task = find(taskId);
    if (task != nullptr) {
        owners[task->owner].insert(taskId);
    }
}

std::size_t Registry::revision() const {
    return tasks.size();
}

}  // namespace engine
