#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

bool store_get(const Store *store, int id, Record *out) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->rows[i].id == id) {
            *out = store->rows[i];
            return true;
        }
    }
    return false;
}

bool store_insert(Store *store, const Record *record) {
    if (store->count >= MAX_RECORDS) {
        return false;
    }
    for (int i = 0; i < store->count; i += 1) {
        if (store->rows[i].id == record->id) {
            return false;
        }
    }
    store->rows[store->count] = *record;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, int id, Record *out) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->rows[i].id == id) {
            *out = store->rows[i];
            int moving = store->count - i - 1;
            if (moving > 0) {
                memmove(&store->rows[i], &store->rows[i + 1],
                    (size_t)moving * sizeof(Record));
            }
            store->count -= 1;
            return true;
        }
    }
    return false;
}

bool store_replace(Store *store, const Record *record) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->rows[i].id == record->id) {
            store->rows[i] = *record;
            return true;
        }
    }
    return false;
}

int store_all(const Store *store, Record *out) {
    for (int i = 0; i < store->count; i += 1) {
        out[i] = store->rows[i];
    }
    qsort(out, (size_t)store->count, sizeof(Record), compare_id);
    return store->count;
}
