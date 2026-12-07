#include "app.hpp"

using namespace std;

void History::record_set(const Store &store, const string &name) {
    Entry entry;
    entry.kind = "set";
    entry.name = name;
    entry.old_exists = store.contains(name);
    long long value = 0;
    if (entry.old_exists) {
        store.get(name, value);
    }
    entry.old_value = value;
    entries.push_back(entry);
}

void History::record_delete(const Store &store, const string &name) {
    Entry entry;
    entry.kind = "delete";
    entry.name = name;
    entry.old_exists = true;
    long long value = 0;
    store.get(name, value);
    entry.old_value = value;
    entries.push_back(entry);
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

bool History::undo(Store &store) {
    if (entries.empty()) {
        return false;
    }
    Entry action = entries.back();
    entries.pop_back();
    if (action.old_exists) {
        if (!store.contains(action.name) && store.size() >= MAX_VARS) {
            return false;
        }
        store.set(action.name, action.old_value);
    } else {
        store.remove(action.name);
    }
    return true;
}
