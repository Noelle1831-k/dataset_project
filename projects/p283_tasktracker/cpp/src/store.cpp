#include "app.hpp"

Task::Task() : priority(0), duration(0), deadline(0), progress(0) {
}

Task::Task(const std::string &id, const std::string &name, int prio,
           int length, int due, int done)
    : task_id(id), title(name), priority(prio), duration(length),
      deadline(due), progress(done) {
}

Task Task::clone() const {
    return Task(task_id, title, priority, duration, deadline, progress);
}

std::string Task::status() const {
    if (progress <= 0) {
        return "PENDING";
    }
    if (progress >= 100) {
        return "DONE";
    }
    return "ACTIVE";
}

Task *Store::get(const std::string &task_id) {
    auto found = tasks.find(task_id);
    if (found == tasks.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Store::exists(const std::string &task_id) const {
    return tasks.find(task_id) != tasks.end();
}

void Store::insert(const Task &task) {
    tasks[task.task_id] = task;
}

bool Store::remove(const std::string &task_id) {
    return tasks.erase(task_id) > 0;
}

std::vector<Task *> Store::ordered() {
    std::vector<Task *> result;
    for (auto &entry : tasks) {
        result.push_back(&entry.second);
    }
    return result;
}

int Store::count() const {
    return static_cast<int>(tasks.size());
}

