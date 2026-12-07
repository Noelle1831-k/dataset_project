#include "app.h"

void copy_field(char *destination, size_t capacity, const char *source) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        destination[index] = source[index];
        index += 1;
    }
    destination[index] = '\0';
}

void make_threat(Threat *record, const char *id, int severity, int confidence,
                 const char *source, int status) {
    copy_field(record->id, FIELD_MAX, id);
    record->severity = severity;
    record->confidence = confidence;
    copy_field(record->source, FIELD_MAX, source);
    record->status = status;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_full(const Store *store) {
    return store->count >= CAPACITY;
}

Threat *store_find(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, id) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

int store_index_of(const Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_insert(Store *store, const Threat *record) {
    if (store_full(store) || store_find(store, record->id) != NULL) {
        return 0;
    }
    store->items[store->count] = *record;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *id, Threat *removed) {
    int index = store_index_of(store, id);
    if (index < 0) {
        return 0;
    }
    if (removed != NULL) {
        *removed = store->items[index];
    }
    int cursor = index;
    while (cursor + 1 < store->count) {
        store->items[cursor] = store->items[cursor + 1];
        cursor += 1;
    }
    store->count -= 1;
    return 1;
}

int store_replace(Store *store, const char *id, const Threat *record) {
    int index = store_index_of(store, id);
    if (index < 0) {
        return 0;
    }
    store->items[index] = *record;
    return 1;
}
