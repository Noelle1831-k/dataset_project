#include "app.h"

Vendor *find_vendor(Store *store, int id) {
    return store_get(store, id);
}

int list_by_tier(Store *store, char tier, Vendor **out, int cap) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        if (store->items[index].tier == tier) {
            if (total < cap) {
                out[total] = &store->items[index];
            }
            total += 1;
        }
        index += 1;
    }
    return total;
}

int alert_vendors(Store *store, Vendor **out, int cap) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        if (is_alert(&store->items[index])) {
            if (total < cap) {
                out[total] = &store->items[index];
            }
            total += 1;
        }
        index += 1;
    }
    return total;
}

int alert_count(Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        if (is_alert(&store->items[index])) {
            total += 1;
        }
        index += 1;
    }
    return total;
}
