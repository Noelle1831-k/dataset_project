#include "app.hpp"

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

void add_vendor(Store &store, const Vendor &vendor) {
    store_put(store, vendor);
}

bool update_vendor(Store &store, const UpdateArgs &args) {
    Vendor *vendor = store_get(store, args.id);
    if (vendor == NULL) {
        return false;
    }
    if (args.field == "name") {
        vendor->name = args.text;
    } else if (args.field == "tier") {
        vendor->tier = args.text;
    } else if (args.field == "score") {
        vendor->score = static_cast<int>(args.number);
    } else {
        vendor->spend = args.number;
    }
    return true;
}

bool delete_vendor(Store &store, int id) {
    return store_remove(store, id);
}

int review_vendor(Store &store, int id, int delta) {
    Vendor *vendor = store_get(store, id);
    if (vendor == NULL) {
        return -1;
    }
    int updated = clamp_value(vendor->score + delta, 0, MAX_SCORE);
    vendor->score = updated;
    return updated;
}

bool is_alert(const Vendor &vendor) {
    if (vendor.score < 500) {
        return true;
    }
    if (vendor.spend > 5000000LL) {
        return true;
    }
    return false;
}
