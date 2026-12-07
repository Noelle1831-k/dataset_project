#include "app.hpp"

bool store_has(const Store &store, long long id) {
    for (size_t index = 0; index < store.records.size(); index += 1) {
        if (store.records[index].id == id) {
            return true;
        }
    }
    return false;
}

const Dir *store_find(const Store &store, long long id) {
    for (size_t index = 0; index < store.records.size(); index += 1) {
        if (store.records[index].id == id) {
            return &store.records[index];
        }
    }
    return NULL;
}

Dir *store_find_mut(Store &store, long long id) {
    for (size_t index = 0; index < store.records.size(); index += 1) {
        if (store.records[index].id == id) {
            return &store.records[index];
        }
    }
    return NULL;
}

bool store_is_full(const Store &store) {
    return static_cast<int>(store.records.size()) >= MAX_DIRS;
}

void store_insert(Store &store, const Dir &record) {
    store.records.push_back(record);
}

bool store_drop(Store &store, long long id) {
    for (size_t index = 0; index < store.records.size(); index += 1) {
        if (store.records[index].id == id) {
            store.records.erase(store.records.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

std::vector<Dir> store_snapshot(const Store &store) {
    std::vector<Dir> rows;
    rows.reserve(store.records.size());
    for (size_t index = 0; index < store.records.size(); index += 1) {
        rows.push_back(store.records[index]);
    }
    return rows;
}

std::vector<Dir> store_owner_index(const Store &store, const std::string &owner) {
    std::vector<Dir> rows = store_snapshot(store);
    std::vector<Dir> chosen;
    size_t index = 0;
    while (index < rows.size()) {
        if (rows[index].owner == owner) {
            chosen.push_back(rows[index]);
        }
        index += 1;
    }
    return chosen;
}
