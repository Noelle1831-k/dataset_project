#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::count() const { return static_cast<i64>(items_.size()); }

const Task *Registry::get(i64 task_id) const {
    auto found = items_.find(task_id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(i64 task_id) const { return items_.find(task_id) != items_.end(); }

Status Registry::add(const Task &task) {
    if (contains(task.task_id)) {
        return Status::Duplicate;
    }
    items_[task.task_id] = task;
    return Status::Ok;
}

bool Registry::replace(const Task &task) {
    auto found = items_.find(task.task_id);
    if (found == items_.end()) {
        return false;
    }
    found->second = task;
    return true;
}

bool Registry::remove(i64 task_id) { return items_.erase(task_id) > 0; }

vector<Task> Registry::all() const {
    vector<Task> tasks;
    for (const auto &entry : items_) {
        tasks.push_back(entry.second);
    }
    std::sort(tasks.begin(), tasks.end(), [](const Task &left, const Task &right) {
        return left.task_id < right.task_id;
    });
    return tasks;
}

i64 Registry::total_minutes() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.duration;
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    for (const auto &entry : items_) {
        state[entry.first] = entry.second;
    }
    return state;
}

void Registry::restore(const Snapshot &state) {
    items_.clear();
    for (const auto &entry : state) {
        items_[entry.first] = entry.second;
    }
}
