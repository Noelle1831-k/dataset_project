#include "app.h"

Record *store_find(Store *store, const char *ident) {
    for (int pos = 0; pos < store->count; pos += 1) {
        if (strcmp(store->records[pos].id, ident) == 0) {
            return &store->records[pos];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Record *record) {
    if (store->count >= MAX_RECORDS) {
        return false;
    }
    store->records[store->count] = *record;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *ident) {
    for (int pos = 0; pos < store->count; pos += 1) {
        if (strcmp(store->records[pos].id, ident) == 0) {
            if (pos + 1 < store->count) {
                memmove(
                    &store->records[pos],
                    &store->records[pos + 1],
                    (size_t)(store->count - pos - 1) * sizeof(Record));
            }
            store->count -= 1;
            return true;
        }
    }
    return false;
}

bool store_replace(Store *store, const Record *record) {
    for (int pos = 0; pos < store->count; pos += 1) {
        if (strcmp(store->records[pos].id, record->id) == 0) {
            store->records[pos] = *record;
            return true;
        }
    }
    return false;
}
