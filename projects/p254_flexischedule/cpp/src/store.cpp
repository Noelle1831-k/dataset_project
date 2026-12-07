#include "app.hpp"

Store::Store() {
    work = 480;
    brk = 15;
    applied = 0;
    limit = 128;
}

int Store::size() const {
    return (int)tasks.size();
}

Task *Store::find(int tid) {
    for (int i = 0; i < (int)tasks.size(); i++) {
        if (tasks[i].tid == tid) {
            return &tasks[i];
        }
    }
    return nullptr;
}

bool Store::has(int tid) const {
    for (int i = 0; i < (int)tasks.size(); i++) {
        if (tasks[i].tid == tid) {
            return true;
        }
    }
    return false;
}

bool Store::insert(const Task &task) {
    if (has(task.tid)) {
        return false;
    }
    if ((int)tasks.size() >= limit) {
        return false;
    }
    tasks.push_back(task);
    return true;
}

bool Store::remove(int tid) {
    for (int i = 0; i < (int)tasks.size(); i++) {
        if (tasks[i].tid == tid) {
            tasks.erase(tasks.begin() + i);
            return true;
        }
    }
    return false;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.work = work;
    snap.brk = brk;
    snap.tasks = tasks;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    work = snap.work;
    brk = snap.brk;
    tasks = snap.tasks;
}

std::vector<int> Store::idsSorted() const {
    std::vector<int> ids;
    for (int i = 0; i < (int)tasks.size(); i++) {
        ids.push_back(tasks[i].tid);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

int Store::capacity() const {
    return work;
}
