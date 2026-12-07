#include "app.h"

void store_init(Store *store) {
    store->entries = (Entry *)malloc(sizeof(Entry) * CAPACITY);
    store->count = 0;
    store->next_id = 1;
    store->touched = 0;
}

void store_free(Store *store) {
    if (store->entries != NULL) {
        free(store->entries);
        store->entries = NULL;
    }
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

bool store_is_full(const Store *store) {
    return store->count >= CAPACITY;
}

int store_find(const Store *store, int eid) {
    for (int i = 0; i < store->count; ++i) {
        if (store->entries[i].eid == eid) {
            return i;
        }
    }
    return -1;
}

bool store_has_key(const Store *store, const char *name, const char *folder) {
    for (int i = 0; i < store->count; ++i) {
        const Entry *entry = &store->entries[i];
        if (strcmp(entry->name, name) == 0 && strcmp(entry->folder, folder) == 0) {
            return true;
        }
    }
    return false;
}

int store_allocate(Store *store) {
    int eid = store->next_id;
    store->next_id = eid + 1;
    return eid;
}

bool store_insert(Store *store, const Entry *entry) {
    if (store->count >= CAPACITY) {
        return false;
    }
    store->entries[store->count] = *entry;
    store->count += 1;
    store->touched += 1;
    return true;
}

int store_create(Store *store, const char *name, long long size, const char *folder) {
    Entry entry;
    entry.eid = store_allocate(store);
    entry.size = size;
    snprintf(entry.name, sizeof(entry.name), "%s", name);
    snprintf(entry.folder, sizeof(entry.folder), "%s", folder);
    store_insert(store, &entry);
    return entry.eid;
}

bool store_remove(Store *store, int eid) {
    int index = store_find(store, eid);
    if (index < 0) {
        return false;
    }
    for (int i = index; i < store->count - 1; ++i) {
        store->entries[i] = store->entries[i + 1];
    }
    store->count -= 1;
    store->touched += 1;
    return true;
}

bool store_restore(Store *store, const Entry *entry) {
    if (store_has_key(store, entry->name, entry->folder)) {
        return false;
    }
    return store_insert(store, entry);
}

bool store_set_size(Store *store, int eid, long long size) {
    int index = store_find(store, eid);
    if (index < 0) {
        return false;
    }
    store->entries[index].size = size;
    store->touched += 1;
    return true;
}

void store_reclaim(Store *store, int eid) {
    if (store->next_id == eid + 1) {
        store->next_id = eid;
    }
}

int store_live(const Store *store, Entry *out, int max_rows) {
    int rows = 0;
    for (int i = 0; i < store->count && rows < max_rows; ++i) {
        out[rows] = store->entries[i];
        rows += 1;
    }
    return rows;
}
