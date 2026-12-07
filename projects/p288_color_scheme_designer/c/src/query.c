#include "app.h"

int matches_item(const Item *item, int low, int high, int min_sat) {
    if (item->hue < low || item->hue > high) {
        return 0;
    }
    if (item->sat < min_sat) {
        return 0;
    }
    return 1;
}

int validate_range(long long low, long long high, long long min_sat,
                   int *out_low, int *out_high, int *out_sat) {
    if (!in_range(low, 0, 359) || !in_range(high, 0, 359)) {
        return 0;
    }
    if (low > high) {
        return 0;
    }
    if (!in_range(min_sat, 0, 1000)) {
        return 0;
    }
    *out_low = (int)low;
    *out_high = (int)high;
    *out_sat = (int)min_sat;
    return 1;
}

void run_query(Store *store, int low, int high, int min_sat, Output *out) {
    char ids[MAX_ITEMS][ID_MAX + 1];
    int total = sorted_ids(store, ids);
    int matched = 0;
    int i = 0;
    while (i < total) {
        Item *item = store_get(store, ids[i]);
        if (item != NULL && matches_item(item, low, high, min_sat)) {
            matched += 1;
        }
        i += 1;
    }
    out_push(out, "RESULT %d", matched);
    i = 0;
    while (i < total) {
        Item *item = store_get(store, ids[i]);
        if (item != NULL && matches_item(item, low, high, min_sat)) {
            out_push(out, "ITEM %s %d %d %d %d %s", item->id, item->hue, item->sat,
                     item->bri, score_of(item), item->name);
        }
        i += 1;
    }
}
