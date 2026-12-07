#include "app.hpp"

using namespace std;

long long usageBps(const Task &task) {
    if (task.budget == 0) {
        return task.elapsed == 0 ? 0 : 10000;
    }
    long long scaled = task.elapsed * 10000 / task.budget;
    if (scaled < 10000) {
        return scaled;
    }
    return 10000;
}

void storeAdd(Store &store, const Task &task) {
    store.tasks[task.tid] = task;
}

Task *storeGet(Store &store, int tid) {
    map<int, Task>::iterator it = store.tasks.find(tid);
    if (it == store.tasks.end()) {
        return NULL;
    }
    return &it->second;
}

bool storeRemove(Store &store, int tid) {
    return store.tasks.erase(tid) > 0;
}

vector<Task *> storeOrdered(Store &store) {
    vector<Task *> ordered;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        ordered.push_back(&it->second);
    }
    return ordered;
}

Store storeSnapshot(Store &store) {
    Store clone;
    clone.tasks = store.tasks;
    return clone;
}
