#include "app.h"

static void copy_text(char *dst, size_t cap, const char *src) {
    size_t n = strlen(src);
    if (n >= cap) {
        n = cap - 1;
    }
    memcpy(dst, src, n);
    dst[n] = '\0';
}

Record make_record(int rid, const char *rep, const char *region, int amount, int units) {
    Record rec;
    rec.id = rid;
    copy_text(rec.rep, NAME_LEN, rep);
    copy_text(rec.region, REGION_LEN, region);
    rec.amount = amount;
    rec.units = units;
    return rec;
}

void store_init(Store *store) {
    store->size = 0;
    store->peak_size = 0;
}

int store_lower_bound(Store *store, int id) {
    int lo = 0;
    int hi = store->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (store->items[mid].id < id) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

int store_find(Store *store, int id) {
    int lo = 0;
    int hi = store->size - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (store->items[mid].id == id) {
            return mid;
        }
        if (store->items[mid].id < id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

bool store_has(Store *store, int id) {
    return store_find(store, id) >= 0;
}

Record *store_require(Store *store, int id) {
    int index = store_find(store, id);
    if (index < 0) {
        fail("NOENT");
    }
    return &store->items[index];
}

bool store_insert(Store *store, Record rec) {
    if (rec.id < ID_MIN || rec.id > ID_MAX) {
        fail("RANGE");
    }
    int pos = store_lower_bound(store, rec.id);
    if (pos < store->size && store->items[pos].id == rec.id) {
        fail("DUP");
    }
    if (store->size >= MAX_RECORDS) {
        fail("LIMIT");
    }
    for (int i = store->size; i > pos; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[pos] = rec;
    store->size += 1;
    if (store->size > store->peak_size) {
        store->peak_size = store->size;
    }
    return true;
}

bool store_remove(Store *store, int id, Record *out) {
    int index = store_find(store, id);
    if (index < 0) {
        fail("NOENT");
    }
    if (out != NULL) {
        *out = store->items[index];
    }
    for (int i = index; i + 1 < store->size; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->size -= 1;
    return true;
}

bool store_replace(Store *store, int id, int amount, int units) {
    int index = store_find(store, id);
    if (index < 0) {
        fail("NOENT");
    }
    store->items[index].amount = amount;
    store->items[index].units = units;
    return true;
}
