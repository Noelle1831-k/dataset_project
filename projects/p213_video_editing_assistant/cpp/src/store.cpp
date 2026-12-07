#include "app.hpp"

Store::Store() : capacity(2048) {
}

Item make_item(const std::string &id, int duration_ms, int quality, int cuts) {
    Item item;
    item.id = id;
    item.duration_ms = duration_ms;
    item.quality = quality;
    item.cuts = cuts;
    item.cut_ms = 0;
    item.transition_ms = 500;
    item.boost = 0;
    item.edits = 0;
    return item;
}

bool store_insert(Store &store, const Item &item) {
    if (store.items.size() >= store.capacity) {
        return false;
    }
    store.items[item.id] = item;
    return true;
}

bool store_contains(const Store &store, const std::string &id) {
    return store.items.find(id) != store.items.end();
}

Item *store_find(Store &store, const std::string &id) {
    std::map<std::string, Item>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return NULL;
    }
    return &(it->second);
}

bool store_replace(Store &store, const Item &item) {
    store.items[item.id] = item;
    return true;
}

bool store_remove(Store &store, const std::string &id) {
    std::map<std::string, Item>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return false;
    }
    store.items.erase(it);
    return true;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
