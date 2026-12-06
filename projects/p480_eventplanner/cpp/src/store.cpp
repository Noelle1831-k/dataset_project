#include "app.hpp"

using namespace std;

Store new_store() {
    Store store;
    store.vendors.clear();
    store.events.clear();
    return store;
}

Vendor *find_vendor(Store &store, int vid) {
    for (size_t i = 0; i < store.vendors.size(); i += 1) {
        if (store.vendors[i].vid == vid) {
            return &store.vendors[i];
        }
    }
    return NULL;
}

Event *find_event(Store &store, int eid) {
    for (size_t i = 0; i < store.events.size(); i += 1) {
        if (store.events[i].eid == eid) {
            return &store.events[i];
        }
    }
    return NULL;
}

bool add_vendor(Store &store, const Vendor &vendor) {
    if (find_vendor(store, vendor.vid) != NULL) {
        return false;
    }
    store.vendors.push_back(vendor);
    return true;
}

bool add_event(Store &store, const Event &event) {
    if (find_event(store, event.eid) != NULL) {
        return false;
    }
    store.events.push_back(event);
    return true;
}

int vendor_count(const Store &store) {
    return static_cast<int>(store.vendors.size());
}
