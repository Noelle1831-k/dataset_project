#include "app.hpp"

namespace {
const std::size_t CAPACITY = 200;
}

Record *store_find(Store &store, const std::string &ident) {
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        if (store.records[pos].id == ident) {
            return &store.records[pos];
        }
    }
    return nullptr;
}

bool store_add(Store &store, const Record &record) {
    if (store.records.size() >= CAPACITY) {
        return false;
    }
    store.records.push_back(record);
    return true;
}

bool store_remove(Store &store, const std::string &ident) {
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        if (store.records[pos].id == ident) {
            store.records.erase(store.records.begin() + static_cast<long>(pos));
            return true;
        }
    }
    return false;
}

bool store_replace(Store &store, const Record &record) {
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        if (store.records[pos].id == record.id) {
            store.records[pos] = record;
            return true;
        }
    }
    return false;
}
