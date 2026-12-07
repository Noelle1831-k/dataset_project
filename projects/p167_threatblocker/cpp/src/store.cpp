#include "app.hpp"

void store_init(Store &store) {
    store.rules.clear();
    store.history.clear();
    store.seq = 0;
}

int store_size(const Store &store) {
    return static_cast<int>(store.rules.size());
}

Rule *store_get(Store &store, int rid) {
    std::map<int, Rule>::iterator found = store.rules.find(rid);
    if (found == store.rules.end()) {
        return NULL;
    }
    return &found->second;
}

std::vector<Rule> store_ordered(const Store &store) {
    std::vector<Rule> rows;
    std::map<int, Rule>::const_iterator it = store.rules.begin();
    while (it != store.rules.end()) {
        rows.push_back(it->second);
        ++it;
    }
    return rows;
}

void store_snapshot(Store &store) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(store.rules);
    store.seq += 1;
}

int store_restore(Store &store) {
    if (store.history.empty()) {
        return -1;
    }
    store.rules = store.history.back();
    store.history.pop_back();
    return static_cast<int>(store.rules.size());
}
