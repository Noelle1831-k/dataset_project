#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(i64 budgetValue) {
    budget_ = budgetValue;
    initialized_ = true;
    seq_ = 0;
    tasks_.clear();
}

bool Registry::initialized() const { return initialized_; }

i64 Registry::budget() const { return budget_; }

i64 Registry::seq() const { return seq_; }

void Registry::advanceSeq() { ++seq_; }

Task *Registry::find(const string &tid) {
    for (Task &task : tasks_) {
        if (task.tid == tid) return &task;
    }
    return nullptr;
}

void Registry::add(const Task &task) { tasks_.push_back(task); }

int Registry::remove(Task *task) {
    for (size_t index = 0; index < tasks_.size(); ++index) {
        if (&tasks_[index] == task) {
            tasks_.erase(tasks_.begin() + static_cast<long>(index));
            return static_cast<int>(index);
        }
    }
    return -1;
}

void Registry::insert(int index, const Task &task) {
    int where = index < 0 || static_cast<size_t>(index) > tasks_.size()
        ? static_cast<int>(tasks_.size()) : index;
    tasks_.insert(tasks_.begin() + where, task);
}

Totals Registry::totals() const {
    Totals result;
    for (const Task &task : tasks_) {
        string state = task.status();
        if (state == "pending") ++result.pending;
        else if (state == "active") ++result.active;
        else ++result.done;
        result.planned += task.duration;
        result.used += task.progress;
    }
    return result;
}

vector<Task *> Registry::byStatus(const string &status) {
    vector<Task *> result;
    for (Task &task : tasks_) {
        if (status.empty() || task.status() == status) result.push_back(&task);
    }
    return result;
}

size_t Registry::count() const { return tasks_.size(); }

const vector<Task> &Registry::all() const { return tasks_; }
