#include "app.h"

int rank_catalog(Catalog *cat, int k, int *out, int cap) {
    int ids[MAX_OBJECTS];
    int n = 0;
    int limit = 0;
    int i = 0;
    int j = 0;
    if (k <= 0) {
        return 0;
    }
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    i = 1;
    while (i < n) {
        int key_id = ids[i];
        int key_idx = catalog_find(cat, key_id);
        int key_mag = cat->items[key_idx].mag;
        j = i - 1;
        while (j >= 0) {
            int cur_idx = catalog_find(cat, ids[j]);
            if (cat->items[cur_idx].mag < key_mag) {
                break;
            }
            if (cat->items[cur_idx].mag == key_mag && ids[j] < key_id) {
                break;
            }
            ids[j + 1] = ids[j];
            j -= 1;
        }
        ids[j + 1] = key_id;
        i += 1;
    }
    limit = k;
    if (limit > n) {
        limit = n;
    }
    i = 0;
    while (i < limit && i < cap) {
        out[i] = ids[i];
        i += 1;
    }
    return i;
}

int magnitude_spread(Catalog *cat) {
    int ids[MAX_OBJECTS];
    int n = 0;
    int i = 0;
    int lo = 0;
    int hi = 0;
    int first = 1;
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0) {
            int mag = cat->items[idx].mag;
            if (first) {
                lo = mag;
                hi = mag;
                first = 0;
            } else {
                if (mag < lo) {
                    lo = mag;
                }
                if (mag > hi) {
                    hi = mag;
                }
            }
        }
        i += 1;
    }
    if (first) {
        return 0;
    }
    return idiv(hi - lo, 1);
}
