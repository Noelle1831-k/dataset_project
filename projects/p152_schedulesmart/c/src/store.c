#include "app.h"

static void copy_text(char *dst, size_t cap, const char *src) {
    size_t used = 0;
    while (src[used] != '\0' && used + 1 < cap) {
        dst[used] = src[used];
        used += 1;
    }
    dst[used] = '\0';
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_index_of(const Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Task *store_find(Store *store, const char *id) {
    int position = store_index_of(store, id);
    if (position < 0) {
        return NULL;
    }
    return &store->items[position];
}

bool store_is_full(const Store *store) {
    return store->count >= MAX_TASKS;
}

bool store_add(Store *store, const char *id, const char *name, int dur, int deadline, int prio) {
    if (store_is_full(store)) {
        return false;
    }
    Task *task = &store->items[store->count];
    copy_text(task->id, sizeof(task->id), id);
    copy_text(task->name, sizeof(task->name), name);
    task->dur = dur;
    task->deadline = deadline;
    task->prio = prio;
    store->count += 1;
    return true;
}

void store_remove_at(Store *store, int position) {
    for (int i = position; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    if (store->count > 0) {
        store->count -= 1;
    }
}

void store_snapshot(const Store *store, Snapshot *out) {
    out->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        out->items[i] = store->items[i];
    }
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    for (int i = 0; i < snap->count; i += 1) {
        store->items[i] = snap->items[i];
    }
}
