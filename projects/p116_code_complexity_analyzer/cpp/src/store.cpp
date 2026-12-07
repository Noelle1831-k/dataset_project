#include "app.hpp"

void store_init(Store *store) {
    store->capacity = 20000;
    store->data.clear();
}

bool store_has(const Store *store, const std::string &ident) {
    return store->data.find(ident) != store->data.end();
}

Item *store_get(Store *store, const std::string &ident) {
    std::map<std::string, Item>::iterator it = store->data.find(ident);
    if (it == store->data.end()) {
        return NULL;
    }
    return &it->second;
}

bool store_put(Store *store, const Item &item) {
    if (static_cast<int>(store->data.size()) >= store->capacity &&
        store->data.find(item.id) == store->data.end()) {
        return false;
    }
    store->data[item.id] = item;
    return true;
}

bool store_remove(Store *store, const std::string &ident) {
    std::map<std::string, Item>::iterator it = store->data.find(ident);
    if (it == store->data.end()) {
        return false;
    }
    store->data.erase(it);
    return true;
}

int store_size(const Store *store) {
    return static_cast<int>(store->data.size());
}

std::vector<std::string> store_ids(const Store *store) {
    std::vector<std::string> keys;
    std::map<std::string, Item>::const_iterator it = store->data.begin();
    while (it != store->data.end()) {
        keys.push_back(it->first);
        ++it;
    }
    return keys;
}

Item make_item(const std::string &ident, const std::string &name, int loc,
               int branches, int loops, int depth, int dupes) {
    Item item;
    item.id = ident;
    item.name = name;
    item.loc = loc;
    item.branches = branches;
    item.loops = loops;
    item.depth = depth;
    item.dupes = dupes;
    return item;
}
