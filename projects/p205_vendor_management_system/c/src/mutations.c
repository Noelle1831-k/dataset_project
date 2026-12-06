#include "app.h"

static int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool add_vendor(Store *store, const Vendor *vendor) {
    return store_put(store, vendor);
}

bool update_vendor(Store *store, const UpdateArgs *args) {
    Vendor *vendor = store_get(store, args->id);
    if (vendor == NULL) {
        return false;
    }
    if (strcmp(args->field, "name") == 0) {
        snprintf(vendor->name, sizeof(vendor->name), "%s", args->text);
    } else if (strcmp(args->field, "tier") == 0) {
        vendor->tier = args->text[0];
    } else if (strcmp(args->field, "score") == 0) {
        vendor->score = (int)args->number;
    } else {
        vendor->spend = args->number;
    }
    return true;
}

bool delete_vendor(Store *store, int id) {
    return store_remove(store, id);
}

int review_vendor(Store *store, int id, int delta) {
    Vendor *vendor = store_get(store, id);
    if (vendor == NULL) {
        return -1;
    }
    int updated = clamp_value(vendor->score + delta, 0, MAX_SCORE);
    vendor->score = updated;
    return updated;
}

bool is_alert(const Vendor *vendor) {
    if (vendor->score < 500) {
        return true;
    }
    if (vendor->spend > 5000000LL) {
        return true;
    }
    return false;
}
