#include "common.hpp"

namespace engine {

Registry::Registry() : totalDur_(0), priCounts_() {
    for (std::size_t i = 0; i < priCounts_.size(); ++i) {
        priCounts_[i] = 0;
    }
}

std::size_t Registry::size() const {
    return tasks_.size();
}

bool Registry::has(const std::string &tid) const {
    return tasks_.find(tid) != tasks_.end();
}

const Task *Registry::get(const std::string &tid) const {
    const auto found = tasks_.find(tid);
    if (found == tasks_.end()) {
        return NULL;
    }
    return &found->second;
}

void Registry::bumpTag(const std::string &tag, i64 delta) {
    auto found = tagCounts_.find(tag);
    if (found == tagCounts_.end()) {
        if (delta > 0) {
            tagCounts_[tag] = delta;
        }
        return;
    }
    found->second += delta;
    if (found->second <= 0) {
        tagCounts_.erase(found);
    }
}

bool Registry::insert(const Task &task) {
    if (tasks_.find(task.tid) != tasks_.end()) {
        return false;
    }
    tasks_[task.tid] = task;
    totalDur_ += task.dur;
    if (task.pri >= 0 && task.pri < static_cast<i64>(priCounts_.size())) {
        priCounts_[static_cast<std::size_t>(task.pri)] += 1;
    }
    bumpTag(task.tag, 1);
    return true;
}

bool Registry::replace(const Task &task) {
    auto found = tasks_.find(task.tid);
    if (found == tasks_.end()) {
        return false;
    }
    const Task &previous = found->second;
    totalDur_ += task.dur - previous.dur;
    if (previous.pri >= 0 && previous.pri < static_cast<i64>(priCounts_.size())) {
        priCounts_[static_cast<std::size_t>(previous.pri)] -= 1;
    }
    if (task.pri >= 0 && task.pri < static_cast<i64>(priCounts_.size())) {
        priCounts_[static_cast<std::size_t>(task.pri)] += 1;
    }
    bumpTag(previous.tag, -1);
    bumpTag(task.tag, 1);
    found->second = task;
    return true;
}

bool Registry::erase(const std::string &tid, Task *removed) {
    auto found = tasks_.find(tid);
    if (found == tasks_.end()) {
        return false;
    }
    const Task previous = found->second;
    if (removed != NULL) {
        *removed = previous;
    }
    totalDur_ -= previous.dur;
    if (previous.pri >= 0 && previous.pri < static_cast<i64>(priCounts_.size())) {
        priCounts_[static_cast<std::size_t>(previous.pri)] -= 1;
    }
    bumpTag(previous.tag, -1);
    tasks_.erase(found);
    return true;
}

std::vector<Task> Registry::all() const {
    std::vector<Task> records;
    records.reserve(tasks_.size());
    for (const auto &entry : tasks_) {
        records.push_back(entry.second);
    }
    return records;
}

std::vector<Task> Registry::snapshot() const {
    std::vector<Task> records = all();
    for (auto &task : records) {
        task = task.clone();
    }
    return records;
}

std::size_t Registry::restore(const std::vector<Task> &tasks) {
    tasks_.clear();
    tagCounts_.clear();
    totalDur_ = 0;
    for (std::size_t i = 0; i < priCounts_.size(); ++i) {
        priCounts_[i] = 0;
    }
    for (const auto &task : tasks) {
        insert(task);
    }
    return tasks_.size();
}

i64 Registry::totalDuration() const {
    return totalDur_;
}

const std::array<i64, 6> &Registry::priCounts() const {
    return priCounts_;
}

const std::map<std::string, i64> &Registry::tagCounts() const {
    return tagCounts_;
}

}  // namespace engine
