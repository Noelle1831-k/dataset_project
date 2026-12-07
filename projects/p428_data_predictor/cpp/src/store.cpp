#include "app.hpp"

Row::Row() : id(0), x1(0), x2(0), y(0) {
}

Row::Row(int record_id, long long first, long long second, long long target)
    : id(record_id), x1(first), x2(second), y(target) {
}

int store_size(const Store &store) {
    return static_cast<int>(store.rows.size());
}

Row *store_find(Store &store, int record_id) {
    std::map<int, Row>::iterator it = store.rows.find(record_id);
    if (it == store.rows.end()) {
        return NULL;
    }
    return &(it->second);
}

bool store_add(Store &store, const Row &row) {
    if (store.rows.find(row.id) != store.rows.end()) {
        return false;
    }
    if (store_size(store) >= kCapacity) {
        return false;
    }
    store.rows[row.id] = row;
    return true;
}

bool store_replace(Store &store, const Row &row) {
    std::map<int, Row>::iterator it = store.rows.find(row.id);
    if (it == store.rows.end()) {
        return false;
    }
    it->second = row;
    return true;
}

bool store_remove(Store &store, int record_id) {
    std::map<int, Row>::iterator it = store.rows.find(record_id);
    if (it == store.rows.end()) {
        return false;
    }
    store.rows.erase(it);
    return true;
}

std::vector<Row> store_rows(const Store &store) {
    std::vector<Row> rows;
    rows.reserve(store.rows.size());
    for (std::map<int, Row>::const_iterator it = store.rows.begin();
         it != store.rows.end(); ++it) {
        rows.push_back(it->second);
    }
    return rows;
}
