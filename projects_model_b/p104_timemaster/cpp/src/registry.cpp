#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const std::string &tid) const {
    return tasks_.find(tid) != tasks_.end();
}

const Task *Registry::find(const std::string &tid) const {
    auto it = tasks_.find(tid);
    if (it == tasks_.end()) {
        return nullptr;
    }
    return &it->second;
}

void Registry::insert(const Task &task) {
    tasks_[task.tid] = task;
    order_.push_back(task.tid);
}

void Registry::replace(const Task &task) {
    if (tasks_.find(task.tid) == tasks_.end()) {
        order_.push_back(task.tid);
    }
    tasks_[task.tid] = task;
}

bool Registry::remove(const std::string &tid) {
    auto it = tasks_.find(tid);
    if (it == tasks_.end()) {
        return false;
    }
    tasks_.erase(it);
    order_.erase(std::remove(order_.begin(), order_.end(), tid), order_.end());
    return true;
}

std::vector<Task> Registry::all() const {
    vector<Task> output;
    for (const string &tid : order_) {
        auto it = tasks_.find(tid);
        if (it != tasks_.end()) {
            output.push_back(it->second);
        }
    }
    return output;
}

std::vector<Task> Registry::day_tasks(i64 day) const {
    vector<Task> output;
    for (const Task &task : all()) {
        if (task.day == day) {
            output.push_back(task);
        }
    }
    return output;
}

std::vector<i64> Registry::days() const {
    vector<i64> output;
    for (const auto &entry : tasks_) {
        i64 day = entry.second.day;
        if (std::find(output.begin(), output.end(), day) == output.end()) {
            output.push_back(day);
        }
    }
    std::sort(output.begin(), output.end());
    return output;
}

i64 Registry::day_load(i64 day) const {
    i64 total = 0;
    for (const auto &entry : tasks_) {
        const Task &task = entry.second;
        if (task.day == day && task.state != TaskState::Skipped) {
            total += task.dur;
        }
    }
    return total;
}
