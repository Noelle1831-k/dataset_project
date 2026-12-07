#include "app.hpp"

Store::Store() {
    capacity = STORE_CAPACITY;
}

int Store::find(int iid) const {
    int lo = 0;
    int hi = static_cast<int>(items.size()) - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int cur = items[static_cast<std::size_t>(mid)].iid;
        if (cur == iid) {
            return mid;
        }
        if (cur < iid) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

std::string Store::insert(const Item &item) {
    if (static_cast<int>(items.size()) >= capacity) {
        return "ERR FULL";
    }
    std::size_t pos = items.size();
    for (std::size_t i = 0; i < items.size(); i += 1) {
        if (items[i].iid > item.iid) {
            pos = i;
            break;
        }
    }
    items.insert(items.begin() + static_cast<long>(pos), item);
    return "";
}

bool Store::removeAt(int idx, Item &out) {
    if (idx < 0 || idx >= static_cast<int>(items.size())) {
        return false;
    }
    out = items[static_cast<std::size_t>(idx)];
    items.erase(items.begin() + idx);
    return true;
}

int Store::count() const {
    return static_cast<int>(items.size());
}
