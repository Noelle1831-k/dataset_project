#include "app.hpp"

static int findIndex(const Store &store, const std::string &pid) {
    for (std::size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].id == pid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Store newStore() {
    Store store;
    store.items.clear();
    store.ids.clear();
    return store;
}

int pointCount(const Store &store) {
    return static_cast<int>(store.items.size());
}

const Point *findPoint(const Store &store, const std::string &pid) {
    int at = findIndex(store, pid);
    if (at < 0) {
        return NULL;
    }
    return &store.items[static_cast<std::size_t>(at)];
}

bool insertPoint(Store &store, const std::string &pid, const std::string &metric, long long value) {
    if (pointCount(store) >= MAX_POINTS) {
        return false;
    }
    if (findIndex(store, pid) >= 0) {
        return false;
    }
    Point record;
    record.id = pid;
    record.metric = metric;
    record.value = value;
    store.items.push_back(record);
    store.ids.push_back(pid);
    return true;
}

bool removePoint(Store &store, const std::string &pid, Point &out) {
    int at = findIndex(store, pid);
    if (at < 0) {
        return false;
    }
    out = store.items[static_cast<std::size_t>(at)];
    store.items.erase(store.items.begin() + at);
    for (std::size_t i = 0; i < store.ids.size(); i += 1) {
        if (store.ids[i] == pid) {
            store.ids.erase(store.ids.begin() + static_cast<long>(i));
            break;
        }
    }
    return true;
}

bool overwriteValue(Store &store, const std::string &pid, long long value, long long &old_value) {
    int at = findIndex(store, pid);
    if (at < 0) {
        return false;
    }
    Point &item = store.items[static_cast<std::size_t>(at)];
    old_value = item.value;
    item.value = value;
    return true;
}

std::vector<Point> collectMetric(const Store &store, const std::string &metric) {
    std::vector<Point> picked;
    for (std::size_t i = 0; i < store.ids.size(); i += 1) {
        const Point *item = findPoint(store, store.ids[i]);
        if (item == NULL) {
            continue;
        }
        if (metric != "*" && item->metric != metric) {
            continue;
        }
        picked.push_back(*item);
    }
    return picked;
}
