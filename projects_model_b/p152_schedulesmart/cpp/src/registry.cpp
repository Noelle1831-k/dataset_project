#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Task &task) {
    if (tasks_.count(task.id) != 0) {
        return false;
    }
    tasks_[task.id] = task;
    return true;
}

bool Registry::contains(const string &id) const {
    return tasks_.count(id) != 0;
}

const Task *Registry::get(const string &id) const {
    auto found = tasks_.find(id);
    return found == tasks_.end() ? nullptr : &found->second;
}

bool Registry::replace(const Task &task) {
    auto found = tasks_.find(task.id);
    if (found == tasks_.end()) {
        return false;
    }
    found->second = task;
    return true;
}

bool Registry::remove(const string &id) {
    return tasks_.erase(id) > 0;
}

vector<Task> Registry::all() const {
    vector<Task> result;
    result.reserve(tasks_.size());
    for (const auto &entry : tasks_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return tasks_.size();
}

vector<Task> Registry::snapshot() const {
    return all();
}

size_t Registry::restore(const vector<Task> &snapshot) {
    tasks_.clear();
    for (const Task &task : snapshot) {
        tasks_[task.id] = task;
    }
    return tasks_.size();
}
