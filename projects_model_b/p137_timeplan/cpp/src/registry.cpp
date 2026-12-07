#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Task &task) {
    if (tasks_.count(task.id) > 0) {
        return false;
    }
    tasks_[task.id] = task;
    order_.push_back(task.id);
    return true;
}

Task *Registry::get(const string &id) {
    auto it = tasks_.find(id);
    return it == tasks_.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &id) {
    auto it = tasks_.find(id);
    if (it == tasks_.end()) {
        return false;
    }
    tasks_.erase(it);
    order_.erase(find(order_.begin(), order_.end(), id));
    return true;
}

vector<Task> Registry::all() const {
    vector<Task> rows;
    rows.reserve(order_.size());
    for (const string &id : order_) {
        rows.push_back(tasks_.at(id));
    }
    return rows;
}

vector<Task> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Task> &rows) {
    tasks_.clear();
    order_.clear();
    for (const Task &row : rows) {
        add(row);
    }
}

i64 Registry::count_status(Status status) const {
    i64 total = 0;
    for (const Task &task : all()) {
        if (task_status(task) == status) {
            total += 1;
        }
    }
    return total;
}

Task *Registry::find_conflict(const string &id, i64 start, i64 end) {
    for (const string &key : order_) {
        Task &task = tasks_.at(key);
        if (task.id == id || task.length == 0) {
            continue;
        }
        if (task_status(task) == Status::Planned && start < task.start + task.length && task.start < end) {
            return &task;
        }
    }
    return nullptr;
}
