#include "app.hpp"

int store_find(const Store &store, const std::string &aid) {
    for (size_t i = 0; i < store.items.size(); i++) {
        if (store.items[i].aid == aid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool store_put(Store &store, const Alert &alert) {
    int index = store_find(store, alert.aid);
    if (index >= 0) {
        store.items[index] = alert;
        return true;
    }
    if (store.items.size() >= static_cast<size_t>(STORE_CAPACITY)) {
        return false;
    }
    store.items.push_back(alert);
    return true;
}

bool store_remove(Store &store, const std::string &aid) {
    int index = store_find(store, aid);
    if (index < 0) {
        return false;
    }
    store.items.erase(store.items.begin() + index);
    return true;
}

int store_size(const Store &store) {
    return static_cast<int>(store.items.size());
}

bool store_is_full(const Store &store) {
    return store.items.size() >= static_cast<size_t>(STORE_CAPACITY);
}

static bool by_id(const Alert &left, const Alert &right) {
    return left.aid < right.aid;
}

std::vector<Alert> store_sorted(const Store &store) {
    std::vector<Alert> rows = store.items;
    std::sort(rows.begin(), rows.end(), by_id);
    return rows;
}

std::vector<Alert> store_active(const Store &store) {
    std::vector<Alert> rows;
    for (size_t i = 0; i < store.items.size(); i++) {
        if (store.items[i].status == "ACTIVE") {
            rows.push_back(store.items[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), by_id);
    return rows;
}
