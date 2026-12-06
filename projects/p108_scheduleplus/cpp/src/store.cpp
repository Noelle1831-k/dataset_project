#include "app.hpp"

TaskStore::TaskStore() {
    seq = 0;
}

void TaskStore::clear() {
    tasks.clear();
    seq = 0;
}

int TaskStore::size() const {
    return static_cast<int>(tasks.size());
}

bool TaskStore::has(const std::string &tid) const {
    return tasks.find(tid) != tasks.end();
}

Task *TaskStore::get(const std::string &tid) {
    std::map<std::string, Task>::iterator it = tasks.find(tid);
    if (it == tasks.end()) {
        return NULL;
    }
    return &it->second;
}

const Task *TaskStore::get(const std::string &tid) const {
    std::map<std::string, Task>::const_iterator it = tasks.find(tid);
    if (it == tasks.end()) {
        return NULL;
    }
    return &it->second;
}

void TaskStore::put(const Task &task) {
    tasks[task.id] = task;
    seq += 1;
}

bool TaskStore::remove(const std::string &tid) {
    std::map<std::string, Task>::iterator it = tasks.find(tid);
    if (it == tasks.end()) {
        return false;
    }
    tasks.erase(it);
    seq += 1;
    return true;
}

std::vector<Task> TaskStore::allTasks() const {
    std::vector<Task> out;
    for (std::map<std::string, Task>::const_iterator it = tasks.begin(); it != tasks.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}
