#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::isFull() const {
    return items_.size() >= kCapacity;
}

bool Registry::has(const string& tid) const {
    return items_.find(tid) != items_.end();
}

Task* Registry::find(const string& tid) {
    unordered_map<string, Task>::iterator it = items_.find(tid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Task* Registry::find(const string& tid) const {
    unordered_map<string, Task>::const_iterator it = items_.find(tid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::add(const Task& task) {
    if (isFull() || items_.find(task.tid) != items_.end()) {
        return false;
    }
    items_.insert(make_pair(task.tid, task));
    inserted += 1;
    return true;
}

bool Registry::remove(const string& tid) {
    unordered_map<string, Task>::iterator it = items_.find(tid);
    if (it == items_.end()) {
        return false;
    }
    items_.erase(it);
    removed += 1;
    return true;
}

void Registry::restore(const string& tid, const Task& snapshot) {
    unordered_map<string, Task>::iterator it = items_.find(tid);
    if (it == items_.end()) {
        items_.insert(make_pair(tid, snapshot));
        inserted += 1;
    } else {
        it->second = snapshot;
    }
}

vector<Task> Registry::all() const {
    vector<Task> tasks;
    tasks.reserve(items_.size());
    for (unordered_map<string, Task>::const_iterator it = items_.begin();
         it != items_.end(); ++it) {
        tasks.push_back(it->second);
    }
    return tasks;
}

size_t Registry::count() const {
    return items_.size();
}

map<string, i64> Registry::categoryCounts() const {
    map<string, i64> counts;
    for (size_t index = 0; index < 5; ++index) {
        counts[kCategories[index]] = 0;
    }
    for (unordered_map<string, Task>::const_iterator it = items_.begin();
         it != items_.end(); ++it) {
        counts[it->second.cat] += 1;
    }
    return counts;
}
