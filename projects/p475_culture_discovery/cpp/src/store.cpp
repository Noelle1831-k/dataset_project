#include "app.hpp"

#include <set>

Store newStore() {
    Store store;
    return store;
}

Entry *storeGet(Store &store, const std::string &id) {
    std::map<std::string, Entry>::iterator found = store.items.find(id);
    if (found == store.items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool storeExists(const Store &store, const std::string &id) {
    return store.items.find(id) != store.items.end();
}

int storeCount(const Store &store) {
    return static_cast<int>(store.items.size());
}

bool storeFull(const Store &store) {
    return store.items.size() >= 1000;
}

bool storeInsert(Store &store, const Entry &entry) {
    if (storeFull(store)) {
        return false;
    }
    store.items[entry.id] = entry;
    return true;
}

bool storeRemove(Store &store, const std::string &id, Entry &removed) {
    std::map<std::string, Entry>::iterator found = store.items.find(id);
    if (found == store.items.end()) {
        return false;
    }
    removed = found->second;
    store.items.erase(found);
    return true;
}

std::vector<Entry> allEntries(const Store &store) {
    std::vector<Entry> result;
    result.reserve(store.items.size());
    for (std::map<std::string, Entry>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

int distinctRegions(const std::vector<Entry> &entries) {
    std::set<std::string> seen;
    for (size_t i = 0; i < entries.size(); i += 1) {
        seen.insert(entries[i].region);
    }
    return static_cast<int>(seen.size());
}
