#include "app.hpp"

using namespace std;

Task::Task() : tid(0), deadline(0), priority(0), effort(0), progress(0), done_day(-1) {
}

Task::Task(int id, int due, int prio, int work, int done_progress, int finished)
    : tid(id), deadline(due), priority(prio), effort(work),
      progress(done_progress), done_day(finished) {
}

string Task::status(int today) const {
    if (done_day >= 0) {
        return "DONE";
    }
    if (deadline < today) {
        return "OVERDUE";
    }
    return "OPEN";
}

Store::Store() : today(0) {
}

void Store::reset(int start_day) {
    today = start_day;
    tasks.clear();
}

int Store::count() const {
    return (int)tasks.size();
}

Task *Store::get(int tid) {
    map<int, Task>::iterator it = tasks.find(tid);
    if (it == tasks.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::insert(const Task &task) {
    if (count() >= MAX_TASKS) {
        return false;
    }
    tasks[task.tid] = task;
    return true;
}

bool Store::remove(int tid) {
    return tasks.erase(tid) > 0;
}

vector<Task> Store::ordered() const {
    vector<Task> result;
    for (map<int, Task>::const_iterator it = tasks.begin(); it != tasks.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

StoreSnapshot take_snapshot(const Store &store) {
    StoreSnapshot snap;
    snap.today = store.today;
    snap.tasks = store.tasks;
    return snap;
}

void restore_snapshot(Store &store, const StoreSnapshot &snap) {
    store.today = snap.today;
    store.tasks = snap.tasks;
}
