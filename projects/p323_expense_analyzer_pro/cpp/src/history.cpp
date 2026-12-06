#include "app.hpp"

namespace {
const std::size_t HISTORY_LIMIT = 64;
}  // namespace

void pushRecord(Store &store, const Record &record) {
    store.history.push_back(record);
    while (store.history.size() > HISTORY_LIMIT) {
        store.history.erase(store.history.begin());
    }
}

bool popRecord(Store &store, Record &out) {
    if (store.history.empty()) {
        return false;
    }
    out = store.history.back();
    store.history.pop_back();
    return true;
}

void applyInverse(Store &store, const Record &record) {
    if (record.kind == "ADD") {
        store.remove(record.id);
        return;
    }
    if (record.kind == "UPDATE") {
        store.put(record.id, record.cat, record.amount, record.date);
        return;
    }
    if (record.kind == "DEL") {
        store.put(record.id, record.cat, record.amount, record.date);
        return;
    }
    if (record.had) {
        store.setBudget(record.cat, record.prev);
    } else {
        store.dropBudget(record.cat);
    }
}
