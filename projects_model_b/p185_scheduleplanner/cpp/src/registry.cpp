#include "common.hpp"

namespace engine {

bool Registry::contains(const std::string &task_id) const {
    return tasks_.find(task_id) != tasks_.end();
}

const Task *Registry::get(const std::string &task_id) const {
    auto found = tasks_.find(task_id);
    if (found == tasks_.end()) {
        return nullptr;
    }
    return &found->second;
}

void Registry::insert(const Task &task) {
    tasks_[task.task_id] = task;
}

void Registry::replace(const Task &task) {
    tasks_[task.task_id] = task;
}

bool Registry::remove(const std::string &task_id) {
    return tasks_.erase(task_id) > 0;
}

std::vector<Task> Registry::all_tasks() const {
    std::vector<Task> result;
    result.reserve(tasks_.size());
    for (const auto &entry : tasks_) {
        result.push_back(entry.second);
    }
    return result;
}

std::size_t Registry::count() const {
    return tasks_.size();
}

Snapshot Registry::snapshot() const {
    return Snapshot{version_, tasks_};
}

void Registry::restore(const Snapshot &saved) {
    version_ = saved.version;
    tasks_ = saved.tasks;
}

i64 Registry::advance() {
    ++version_;
    return version_;
}

} // namespace engine
