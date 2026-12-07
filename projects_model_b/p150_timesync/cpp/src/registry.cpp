#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Task &task) {
    if (find(task.id) != nullptr) {
        return false;
    }
    tasks_.push_back(task);
    return true;
}

Task *Registry::find(const string &id) {
    for (Task &task : tasks_) {
        if (task.id == id) {
            return &task;
        }
    }
    return nullptr;
}

const Task *Registry::find(const string &id) const {
    for (const Task &task : tasks_) {
        if (task.id == id) {
            return &task;
        }
    }
    return nullptr;
}

bool Registry::remove(const string &id) {
    for (size_t index = 0; index < tasks_.size(); ++index) {
        if (tasks_[index].id == id) {
            tasks_.erase(tasks_.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

vector<Task> Registry::snapshot() const {
    return tasks_;
}

void Registry::restore(const vector<Task> &saved) {
    tasks_ = saved;
}

vector<Task> Registry::all() const {
    return tasks_;
}

int Registry::size() const {
    return static_cast<int>(tasks_.size());
}

int Registry::doneCount() const {
    int total = 0;
    for (const Task &task : tasks_) {
        if (task.status == TaskStatus::Done) {
            ++total;
        }
    }
    return total;
}

int Registry::totalDuration() const {
    int total = 0;
    for (const Task &task : tasks_) {
        total += task.duration;
    }
    return total;
}

i64 Registry::totalScore() const {
    i64 total = 0;
    for (const Task &task : tasks_) {
        total += scoreOf(task);
    }
    return total;
}
