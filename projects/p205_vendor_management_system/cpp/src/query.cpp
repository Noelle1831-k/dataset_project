#include "app.hpp"

Vendor *find_vendor(Store &store, int id) {
    return store_get(store, id);
}

std::vector<Vendor> list_by_tier(Store &store, const std::string &tier) {
    std::vector<Vendor> rows;
    std::vector<int> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); ++index) {
        Vendor *vendor = store_get(store, ids[index]);
        if (vendor->tier == tier) {
            rows.push_back(*vendor);
        }
    }
    return rows;
}

std::vector<Vendor *> alert_vendors(Store &store) {
    std::vector<Vendor *> rows;
    std::vector<int> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); ++index) {
        Vendor *vendor = store_get(store, ids[index]);
        if (is_alert(*vendor)) {
            rows.push_back(vendor);
        }
    }
    return rows;
}

int alert_count(Store &store) {
    int total = 0;
    std::vector<int> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); ++index) {
        if (is_alert(*store_get(store, ids[index]))) {
            total += 1;
        }
    }
    return total;
}
