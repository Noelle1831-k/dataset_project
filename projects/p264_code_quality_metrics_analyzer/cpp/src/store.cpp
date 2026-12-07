#include "app.hpp"

std::vector<const Item *> store_all(const Store &store) {
    std::vector<const Item *> result;
    std::map<std::string, Item>::const_iterator it = store.items.begin();
    while (it != store.items.end()) {
        result.push_back(&it->second);
        it++;
    }
    return result;
}

bool store_has(const Store &store, const std::string &ident) {
    return store.items.find(ident) != store.items.end();
}

bool store_full(const Store &store) {
    return store.items.size() >= static_cast<std::size_t>(MAX_MODULES);
}

const Item *store_get(const Store &store, const std::string &ident) {
    std::map<std::string, Item>::const_iterator it = store.items.find(ident);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

Item *store_get_mut(Store &store, const std::string &ident) {
    std::map<std::string, Item>::iterator it = store.items.find(ident);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

bool store_insert(Store &store, const Item &item) {
    if (store_full(store) || store_has(store, item.ident)) {
        return false;
    }
    store.items[item.ident] = item;
    return true;
}

bool store_erase(Store &store, const std::string &ident, Item &out) {
    std::map<std::string, Item>::iterator it = store.items.find(ident);
    if (it == store.items.end()) {
        return false;
    }
    out = it->second;
    store.items.erase(it);
    return true;
}
