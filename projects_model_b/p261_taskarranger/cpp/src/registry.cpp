#include "common.hpp"
using namespace std;
using namespace engine;

bool Repository::add(const Task &task) {
    if (items_.count(task.id) != 0) {
        return false;
    }
    items_[task.id] = cloneTask(task);
    return true;
}

Task *Repository::get(i64 taskId) {
    auto found = items_.find(taskId);
    return found == items_.end() ? nullptr : &found->second;
}

bool Repository::remove(i64 taskId) {
    return items_.erase(taskId) != 0;
}

i64 Repository::count() const {
    return static_cast<i64>(items_.size());
}

vector<Task *> Repository::tasks() {
    vector<Task *> result;
    for (auto &entry : items_) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<Task> Repository::snapshot() const {
    vector<Task> result;
    for (const auto &entry : items_) {
        result.push_back(cloneTask(entry.second));
    }
    return result;
}

void Repository::restore(const vector<Task> &snapshot) {
    items_.clear();
    for (const Task &task : snapshot) {
        items_[task.id] = cloneTask(task);
    }
}

pair<i64, i64> Repository::counts() const {
    i64 pending = 0;
    for (const auto &entry : items_) {
        if (entry.second.status == "PENDING") {
            pending += 1;
        }
    }
    return {pending, static_cast<i64>(items_.size()) - pending};
}

i64 Repository::totalDuration() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.duration;
    }
    return total;
}
