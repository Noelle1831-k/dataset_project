#include "app.hpp"

int storeCount(const Store &store) {
    return (int)store.items.size();
}

int storeIndexOf(const Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

Task *storeFind(Store &store, const std::string &id) {
    int position = storeIndexOf(store, id);
    if (position < 0) {
        return NULL;
    }
    return &store.items[position];
}

bool storeIsFull(const Store &store) {
    return (int)store.items.size() >= MAX_TASKS;
}

void storeAdd(Store &store, const std::string &id, const std::string &name, int dur, int deadline, int prio) {
    Task task;
    task.id = id;
    task.name = name;
    task.dur = dur;
    task.deadline = deadline;
    task.prio = prio;
    store.items.push_back(task);
}

void storeRemoveAt(Store &store, int position) {
    store.items.erase(store.items.begin() + position);
}

Snapshot storeSnapshot(const Store &store) {
    Snapshot snap;
    snap.items = store.items;
    return snap;
}

void storeRestore(Store &store, const Snapshot &snap) {
    store.items = snap.items;
}
