#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::exists(const string &taskId) const {
    return tasks_.find(taskId) != tasks_.end();
}

Task *Registry::fetch(const string &taskId) {
    auto found = tasks_.find(taskId);
    return found == tasks_.end() ? nullptr : &found->second;
}

void Registry::insert(const Task &task) {
    tasks_[task.taskId] = task;
}

bool Registry::remove(const string &taskId) {
    return tasks_.erase(taskId) > 0;
}

vector<Task> Registry::allTasks() const {
    vector<Task> result;
    for (const auto &entry : tasks_) result.push_back(entry.second);
    return result;
}

vector<Task> Registry::ownerTasks(const string &owner) const {
    vector<Task> result;
    for (const auto &entry : tasks_) {
        if (entry.second.owner == owner) result.push_back(entry.second);
    }
    return result;
}

vector<string> Registry::owners() const {
    set<string> names;
    for (const auto &entry : tasks_) names.insert(entry.second.owner);
    return vector<string>(names.begin(), names.end());
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    for (const auto &entry : tasks_) saved.rows[entry.first] = entry.second;
    return saved;
}

void Registry::restore(const Snapshot &snapshot) {
    tasks_ = snapshot.rows;
}

size_t Registry::count() const {
    return tasks_.size();
}
