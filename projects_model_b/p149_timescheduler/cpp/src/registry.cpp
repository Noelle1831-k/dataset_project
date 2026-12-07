#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Task &task) {
    if (items_.find(task.id) != items_.end()) {
        throw CommandError{ErrorCode::Duplicate};
    }
    items_.emplace(task.id, task);
}

Task *Registry::find(const string &task_id) {
    auto found = items_.find(task_id);
    return found == items_.end() ? nullptr : &found->second;
}

const Task *Registry::find(const string &task_id) const {
    auto found = items_.find(task_id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::put(const Task &task) {
    items_[task.id] = task;
}

bool Registry::erase(const string &task_id) {
    return items_.erase(task_id) > 0;
}

vector<Task> Registry::all() const {
    vector<Task> tasks;
    tasks.reserve(items_.size());
    for (const auto &entry : items_) {
        tasks.push_back(entry.second);
    }
    return tasks;
}

size_t Registry::count() const {
    return items_.size();
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.items = all();
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    items_.clear();
    for (const Task &task : snapshot.items) {
        items_[task.id] = task;
    }
}

bool Registry::has_conflict(const Task &task) const {
    if (task.start < 0 || task.start + task.duration > DAY_MINUTES) {
        return true;
    }
    for (const auto &entry : items_) {
        if (entry.first != task.id && dom_conflict(task, entry.second)) {
            return true;
        }
    }
    return false;
}

i64 Registry::scheduled_count() const {
    i64 count = 0;
    for (const auto &entry : items_) {
        count += dom_scheduled(entry.second) ? 1 : 0;
    }
    return count;
}

i64 Registry::scheduled_minutes() const {
    i64 minutes = 0;
    for (const auto &entry : items_) {
        if (dom_scheduled(entry.second)) {
            minutes += entry.second.duration;
        }
    }
    return minutes;
}
