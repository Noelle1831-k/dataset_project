#include "common.hpp"

namespace engine {

void Registry::add(const Task &task) {
    tasks_[task.id] = task;
}

Task *Registry::get(const std::string &taskId) {
    auto found = tasks_.find(taskId);
    return found == tasks_.end() ? nullptr : &found->second;
}

const Task *Registry::get(const std::string &taskId) const {
    auto found = tasks_.find(taskId);
    return found == tasks_.end() ? nullptr : &found->second;
}

bool Registry::contains(const std::string &taskId) const {
    return tasks_.find(taskId) != tasks_.end();
}

bool Registry::remove(const std::string &taskId) {
    return tasks_.erase(taskId) > 0;
}

std::vector<Task> Registry::allTasks() const {
    std::vector<Task> result;
    result.reserve(tasks_.size());
    for (const auto &entry : tasks_) {
        result.push_back(entry.second);
    }
    return result;
}

void Registry::replace(const Task &task) {
    tasks_[task.id] = task;
}

std::vector<std::pair<i64, i64>> Registry::reservations(
    const std::string &excludeId) const {
    std::vector<std::pair<i64, i64>> result;
    for (const auto &entry : tasks_) {
        const Task &task = entry.second;
        if (task.scheduled() && task.id != excludeId) {
            result.emplace_back(task.start, task.dur);
        }
    }
    return result;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.windowBegin = windowBegin_;
    state.windowEnd = windowEnd_;
    state.tasks.reserve(tasks_.size());
    for (const auto &entry : tasks_) {
        state.tasks.push_back(entry.second.toRecord());
    }
    return state;
}

void Registry::restore(const Snapshot &state) {
    windowBegin_ = state.windowBegin;
    windowEnd_ = state.windowEnd;
    tasks_.clear();
    for (const auto &record : state.tasks) {
        Task task = taskFromRecord(record);
        tasks_[task.id] = task;
    }
}

std::pair<size_t, size_t> Registry::counts() const {
    size_t scheduled = 0;
    for (const auto &entry : tasks_) {
        if (entry.second.scheduled()) {
            ++scheduled;
        }
    }
    return {tasks_.size(), scheduled};
}

void Registry::setWindow(i64 begin, i64 end) {
    windowBegin_ = begin;
    windowEnd_ = end;
}

}  // namespace engine
