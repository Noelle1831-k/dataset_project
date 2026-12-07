#include "app.hpp"

Task::Task()
    : tid(0), name(""), priority(0), duration(0), deadline(0),
      status(0), start(0), finish(0) {
}

Task::Task(int id, const std::string &label, int prio, int dur, int due)
    : tid(id), name(label), priority(prio), duration(dur), deadline(due),
      status(0), start(0), finish(0) {
}

int Store::size() const {
    return static_cast<int>(tasks.size());
}

Task *Store::find(int tid) {
    std::map<int, int>::iterator it = by_id.find(tid);
    if (it == by_id.end()) {
        return NULL;
    }
    return &tasks[static_cast<std::size_t>(it->second)];
}

bool Store::add(const Task &task) {
    if (size() >= 200 || by_id.find(task.tid) != by_id.end()) {
        return false;
    }
    tasks.push_back(task);
    by_id[task.tid] = size() - 1;
    return true;
}

bool Store::remove(int tid) {
    std::map<int, int>::iterator it = by_id.find(tid);
    if (it == by_id.end()) {
        return false;
    }
    int index = it->second;
    tasks.erase(tasks.begin() + index);
    rebuild();
    return true;
}

void Store::rebuild() {
    by_id.clear();
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        by_id[tasks[i].tid] = static_cast<int>(i);
    }
}

std::vector<Task> Store::snapshot() const {
    return tasks;
}

void Store::restore(const std::vector<Task> &snapshot) {
    tasks = snapshot;
    rebuild();
}
