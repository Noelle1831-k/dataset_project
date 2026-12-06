#include "app.hpp"

void storeReset(Store &store) {
    store.items.clear();
    store.byName.clear();
    store.nextId = 1;
}

bool storeNameTaken(const Store &store, const std::string &name) {
    std::map<std::string, int>::const_iterator it = store.byName.find(name);
    return it != store.byName.end();
}

Condition *storeFind(Store &store, int cid) {
    std::map<int, Condition>::iterator it = store.items.find(cid);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

void storeInsert(Store &store, const Condition &cond) {
    store.items[cond.id] = cond;
    store.byName[cond.name] = cond.id;
    if (cond.id >= store.nextId) {
        store.nextId = cond.id + 1;
    }
}

bool storeRemove(Store &store, int cid) {
    std::map<int, Condition>::iterator it = store.items.find(cid);
    if (it == store.items.end()) {
        return false;
    }
    store.byName.erase(it->second.name);
    store.items.erase(it);
    return true;
}

std::vector<Condition *> storeSelected(Store &store, const std::string &mode) {
    std::vector<Condition *> rows;
    std::map<int, Condition>::iterator it = store.items.begin();
    while (it != store.items.end()) {
        Condition &cond = it->second;
        if (mode == "ALL" || cond.status == mode) {
            rows.push_back(&cond);
        }
        ++it;
    }
    return rows;
}

Snapshot storeSnapshot(Store &store) {
    Snapshot snap;
    snap.items = store.items;
    snap.byName = store.byName;
    snap.nextId = store.nextId;
    return snap;
}

void storeRestore(Store &store, const Snapshot &snap) {
    store.items = snap.items;
    store.byName = snap.byName;
    store.nextId = snap.nextId;
}
