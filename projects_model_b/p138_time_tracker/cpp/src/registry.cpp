#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(items_.size());
}

bool Registry::has(const string& id) const {
    return items_.find(id) != items_.end();
}

Task* Registry::get(const string& id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

const Task* Registry::get(const string& id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::add(const Task& task) {
    if (count() >= dom::kMaxTasks || has(task.id)) {
        return false;
    }
    items_.emplace(task.id, task);
    return true;
}

bool Registry::remove(const string& id) {
    return items_.erase(id) > 0;
}

vector<Task> Registry::allTasks() const {
    vector<Task> tasks;
    tasks.reserve(items_.size());
    for (const auto& entry : items_) {
        tasks.push_back(entry.second);
    }
    return tasks;
}

vector<Task> Registry::snapshot() const {
    return allTasks();
}

void Registry::restore(const vector<Task>& snapshot) {
    items_.clear();
    for (const Task& task : snapshot) {
        items_.emplace(task.id, task);
    }
}

int Registry::activeCount() const {
    int total = 0;
    for (const auto& entry : items_) {
        if (entry.second.running) {
            ++total;
        }
    }
    return total;
}

int Registry::alertCount() const {
    int total = 0;
    for (const auto& entry : items_) {
        if (dom::isAlerting(entry.second)) {
            ++total;
        }
    }
    return total;
}
