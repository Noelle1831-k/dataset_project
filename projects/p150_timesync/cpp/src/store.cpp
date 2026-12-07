// Task container, lookups and half-open interval overlap checks.

#include "app.hpp"

using namespace std;

namespace ts {

int Task::end() const {
    return start + dur;
}

Task Task::clone() const {
    Task copy;
    copy.tid = tid;
    copy.title = title;
    copy.prio = prio;
    copy.start = start;
    copy.dur = dur;
    return copy;
}

int Store::count() const {
    return (int)tasks.size();
}

int Store::find(int tid) const {
    for (int i = 0; i < (int)tasks.size(); i += 1) {
        if (tasks[i].tid == tid) {
            return i;
        }
    }
    return -1;
}

Task *Store::get(int tid) {
    int index = find(tid);
    if (index < 0) {
        return NULL;
    }
    return &tasks[index];
}

bool Store::exists(int tid) const {
    return find(tid) >= 0;
}

void Store::insert(const Task &task) {
    int index = find(task.tid);
    if (index >= 0) {
        tasks[index] = task;
        return;
    }
    tasks.push_back(task);
}

bool Store::remove(int tid, Task *out) {
    int index = find(tid);
    if (index < 0) {
        return false;
    }
    if (out != NULL) {
        *out = tasks[index];
    }
    tasks.erase(tasks.begin() + index);
    return true;
}

bool Store::overlaps(int start, int dur, int ignore_id) const {
    int end = start + dur;
    for (int i = 0; i < (int)tasks.size(); i += 1) {
        const Task &task = tasks[i];
        if (task.tid == ignore_id) {
            continue;
        }
        if (start < task.end() && task.start < end) {
            return true;
        }
    }
    return false;
}

int Store::free_minutes() const {
    int used = 0;
    for (int i = 0; i < (int)tasks.size(); i += 1) {
        used += tasks[i].dur;
    }
    return DAY_MIN - used;
}

}
