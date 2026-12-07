#include "app.hpp"

#include <algorithm>

Item *storeFind(Store &store, const std::string &ident) {
    for (Item &item : store.items) {
        if (item.ident == ident) {
            return &item;
        }
    }
    return nullptr;
}

bool storeAdd(Store &store, const Item &item) {
    if (storeFind(store, item.ident) != nullptr) {
        return false;
    }
    store.items.push_back(item);
    return true;
}

bool storeRemove(Store &store, const std::string &ident, Item &removed) {
    for (std::size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].ident == ident) {
            removed = store.items[i];
            store.items.erase(store.items.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

bool storeUpdate(Store &store, const std::string &ident, long long value,
                 long long &old_value) {
    Item *item = storeFind(store, ident);
    if (item == nullptr) {
        return false;
    }
    old_value = item->value;
    item->value = value;
    return true;
}

void storeRestore(Store &store, const Item &item) {
    store.items.push_back(item);
}

std::vector<Item> storeForMetric(const Store &store, const std::string &metric) {
    std::vector<Item> result;
    for (const Item &item : store.items) {
        if (item.metric == metric) {
            result.push_back(item);
        }
    }
    return result;
}

std::vector<std::string> storeMetrics(const Store &store) {
    std::vector<std::string> names;
    for (const Item &item : store.items) {
        if (std::find(names.begin(), names.end(), item.metric) == names.end()) {
            names.push_back(item.metric);
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}

std::size_t storeSize(const Store &store) {
    return store.items.size();
}
