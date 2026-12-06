#include "app.hpp"

int store_count(const Store &store) {
    return static_cast<int>(store.vendors.size());
}

bool store_has(const Store &store, int id) {
    return store.vendors.find(id) != store.vendors.end();
}

Vendor *store_get(Store &store, int id) {
    std::map<int, Vendor>::iterator it = store.vendors.find(id);
    if (it == store.vendors.end()) {
        return NULL;
    }
    return &it->second;
}

void store_put(Store &store, const Vendor &vendor) {
    store.vendors[vendor.id] = vendor;
}

bool store_remove(Store &store, int id) {
    std::map<int, Vendor>::iterator it = store.vendors.find(id);
    if (it == store.vendors.end()) {
        return false;
    }
    store.vendors.erase(it);
    return true;
}

std::vector<int> store_ids(const Store &store) {
    std::vector<int> ids;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

std::vector<Vendor> store_clone(const Store &store) {
    std::vector<Vendor> items;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        items.push_back(it->second);
    }
    return items;
}

void store_load(Store &store, const std::vector<Vendor> &items) {
    store.vendors.clear();
    for (std::size_t index = 0; index < items.size(); ++index) {
        store.vendors[items[index].id] = items[index];
    }
}

int store_tier_count(const Store &store, const std::string &tier) {
    int total = 0;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        if (it->second.tier == tier) {
            total += 1;
        }
    }
    return total;
}
