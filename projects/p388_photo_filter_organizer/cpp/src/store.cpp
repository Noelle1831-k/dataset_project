#include "app.hpp"

using namespace std;

Store new_store() {
    Store store;
    return store;
}

int find_index(const Store &store, int fid) {
    for (size_t idx = 0; idx < store.items.size(); idx += 1) {
        if (store.items[idx].id == fid) {
            return static_cast<int>(idx);
        }
    }
    return -1;
}

Filter *find_filter(Store &store, int fid) {
    int idx = find_index(store, fid);
    if (idx < 0) {
        return nullptr;
    }
    return &store.items[static_cast<size_t>(idx)];
}

bool add_filter(Store &store, const Filter &record) {
    if (store.items.size() >= 200) {
        return false;
    }
    store.items.push_back(record);
    return true;
}

bool remove_filter(Store &store, int fid) {
    int idx = find_index(store, fid);
    if (idx < 0) {
        return false;
    }
    store.items.erase(store.items.begin() + idx);
    return true;
}

vector<Filter> clone_filters(const Store &store) {
    vector<Filter> copy;
    for (const Filter &item : store.items) {
        copy.push_back(item);
    }
    return copy;
}

int store_count(const Store &store) {
    return static_cast<int>(store.items.size());
}
