#include "app.h"

void store_init(FileStore *store) {
    store->count = 0;
}

static int store_index(FileStore *store, int id) {
    for (size_t index = 0; index < store->count; index++) {
        if (store->files[index].id == id) {
            return (int)index;
        }
    }
    return -1;
}

FileItem *store_find(FileStore *store, int id) {
    int index = store_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->files[index];
}

bool store_insert(FileStore *store, const FileItem *record) {
    if (store->count >= STORE_CAP) {
        return false;
    }
    if (store_index(store, record->id) >= 0) {
        return false;
    }
    store->files[store->count] = *record;
    store->count++;
    return true;
}

bool store_remove(FileStore *store, int id, FileItem *removed) {
    int index = store_index(store, id);
    if (index < 0) {
        return false;
    }
    size_t slot = (size_t)index;
    *removed = store->files[slot];
    store->files[slot] = store->files[store->count - 1];
    store->count--;
    return true;
}

bool store_replace(FileStore *store, const FileItem *record) {
    int index = store_index(store, record->id);
    if (index < 0) {
        return false;
    }
    store->files[index] = *record;
    return true;
}
