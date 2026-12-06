#include "app.h"

void store_init(Store *store) {
    store->vendor_count = 0;
    store->event_count = 0;
}

Vendor *find_vendor(Store *store, int vid) {
    int i = 0;
    for (i = 0; i < store->vendor_count; i += 1) {
        if (store->vendors[i].vid == vid) {
            return &store->vendors[i];
        }
    }
    return NULL;
}

Event *find_event(Store *store, int eid) {
    int i = 0;
    for (i = 0; i < store->event_count; i += 1) {
        if (store->events[i].eid == eid) {
            return &store->events[i];
        }
    }
    return NULL;
}

bool add_vendor(Store *store, const Vendor *vendor) {
    if (store->vendor_count >= MAX_VENDORS) {
        return false;
    }
    if (find_vendor(store, vendor->vid) != NULL) {
        return false;
    }
    store->vendors[store->vendor_count] = *vendor;
    store->vendor_count += 1;
    return true;
}

bool add_event(Store *store, const Event *event) {
    if (store->event_count >= MAX_EVENTS) {
        return false;
    }
    if (find_event(store, event->eid) != NULL) {
        return false;
    }
    store->events[store->event_count] = *event;
    store->event_count += 1;
    return true;
}
