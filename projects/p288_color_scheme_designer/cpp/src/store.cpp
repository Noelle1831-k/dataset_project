#include "app.hpp"

int countOf(const Store &store) {
    return static_cast<int>(store.items.size());
}

bool hasItem(const Store &store, const std::string &id) {
    return store.items.find(id) != store.items.end();
}

Item *getItem(Store &store, const std::string &id) {
    std::map<std::string, Item>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

void insertItem(Store &store, const Item &item) {
    store.items[item.id] = item;
}

bool removeItem(Store &store, const std::string &id, Item &removed) {
    std::map<std::string, Item>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return false;
    }
    removed = it->second;
    store.items.erase(it);
    return true;
}

bool pushHistory(Store &store, const HistoryRecord &record) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        return false;
    }
    store.history.push_back(record);
    return true;
}

bool popHistory(Store &store, HistoryRecord &out) {
    if (store.history.empty()) {
        return false;
    }
    out = store.history.back();
    store.history.pop_back();
    return true;
}

std::vector<std::string> sortedIds(const Store &store) {
    std::vector<std::string> ids;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

bool canAdd(const Store &store) {
    return countOf(store) < MAX_ITEMS;
}
