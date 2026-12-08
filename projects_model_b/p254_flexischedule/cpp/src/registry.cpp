#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(int id) const {
    return items_.count(id) != 0;
}

Task *Registry::get(int id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

const Task *Registry::get(int id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::add(const Task &task) {
    items_[task.id] = task;
}

void Registry::replace(const Task &task) {
    items_[task.id] = task;
}

bool Registry::remove(int id) {
    return items_.erase(id) != 0;
}

vector<Task> Registry::all_tasks() const {
    vector<Task> tasks;
    for (const auto &entry : items_) tasks.push_back(entry.second);
    return tasks;
}

vector<Task> Registry::active_tasks() const {
    vector<Task> tasks = all_tasks();
    tasks.erase(remove_if(tasks.begin(), tasks.end(), [](const Task &task) {
        return task.status != "ACTIVE";
    }), tasks.end());
    return tasks;
}

vector<Task> Registry::snapshot() const {
    return all_tasks();
}

void Registry::restore(const vector<Task> &snapshot) {
    items_.clear();
    for (const Task &task : snapshot) items_[task.id] = task;
}

int Registry::occupied_minutes() const {
    int total = 0;
    for (const Task &task : active_tasks()) total += task.duration;
    return total;
}

int Registry::size() const {
    return static_cast<int>(items_.size());
}
