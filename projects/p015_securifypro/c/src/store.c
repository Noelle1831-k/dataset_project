#include "app.h"

static int compare_record_id(const void *left, const void *right) {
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
    store->items = NULL;
    store->size = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->items);
    store_init(store);
}

int store_find(const Store *store, int record_id) {
    int index = 0;
    while (index < store->size) {
        if (store->items[index].id == record_id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_exists(const Store *store, int record_id) {
    return store_find(store, record_id) >= 0;
}

bool store_get(const Store *store, int record_id, Record *out) {
    int index = store_find(store, record_id);
    if (index < 0) {
        return false;
    }
    *out = store->items[index];
    return true;
}

static bool ensure_store_capacity(Store *store) {
    Record *grown = NULL;
    int next = 0;
    if (store->size < store->capacity) {
        return true;
    }
    next = store->capacity == 0 ? 8 : store->capacity * 2;
    grown = (Record *)realloc(store->items, (size_t)next * sizeof(Record));
    if (grown == NULL) {
        return false;
    }
    store->items = grown;
    store->capacity = next;
    return true;
}

bool store_add(Store *store, const Record *record) {
    if (!ensure_store_capacity(store)) {
        return false;
    }
    store->items[store->size] = *record;
    store->size += 1;
    return true;
}

bool store_update(Store *store, const Record *record) {
    int index = store_find(store, record->id);
    if (index < 0) {
        return false;
    }
    store->items[index] = *record;
    return true;
}

bool store_remove(Store *store, int record_id) {
    int index = store_find(store, record_id);
    int shift = 0;
    if (index < 0) {
        return false;
    }
    shift = index;
    while (shift + 1 < store->size) {
        store->items[shift] = store->items[shift + 1];
        shift += 1;
    }
    store->size -= 1;
    return true;
}

int store_all(const Store *store, Record **out) {
    Record *copy = NULL;
    int index = 0;
    if (store->size == 0) {
        *out = NULL;
        return 0;
    }
    copy = (Record *)malloc((size_t)store->size * sizeof(Record));
    if (copy == NULL) {
        *out = NULL;
        return 0;
    }
    while (index < store->size) {
        copy[index] = store->items[index];
        index += 1;
    }
    qsort(copy, (size_t)store->size, sizeof(Record), compare_record_id);
    *out = copy;
    return store->size;
}

int store_count(const Store *store) {
    return store->size;
}
