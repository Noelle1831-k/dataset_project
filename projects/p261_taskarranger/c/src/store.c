#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

bool store_reserve(Store *store, int need) {
    if (need <= store->capacity) {
        return true;
    }
    int grown = store->capacity < 4 ? 4 : store->capacity;
    while (grown < need) {
        grown *= 2;
    }
    Task *items = (Task *)realloc(store->items, sizeof(Task) * (size_t)grown);
    if (items == NULL) {
        return false;
    }
    store->items = items;
    store->capacity = grown;
    return true;
}

Task *store_find(Store *store, const char *task_id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].task_id, task_id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Task *task) {
    if (!store_reserve(store, store->count + 1)) {
        return false;
    }
    store->items[store->count] = *task;
    store->count += 1;
    return true;
}

void store_remove(Store *store, const char *task_id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].task_id, task_id) != 0) {
            continue;
        }
        for (int j = i; j + 1 < store->count; j += 1) {
            store->items[j] = store->items[j + 1];
        }
        store->count -= 1;
        return;
    }
}

bool store_overlaps(const Store *store, int start, int duration, const char *skip_id) {
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->items[i];
        if (strcmp(task->task_id, skip_id) == 0 || task->start < 0) {
            continue;
        }
        if (start < task->start + task->duration && task->start < start + duration) {
            return true;
        }
    }
    return false;
}

bool store_snapshot(const Store *store, Store *out) {
    out->items = NULL;
    out->count = store->count;
    out->capacity = store->count;
    if (store->count == 0) {
        return true;
    }
    out->items = (Task *)malloc(sizeof(Task) * (size_t)store->count);
    if (out->items == NULL) {
        out->count = 0;
        out->capacity = 0;
        return false;
    }
    memcpy(out->items, store->items, sizeof(Task) * (size_t)store->count);
    return true;
}

void store_assign(Store *dst, const Store *src) {
    if (dst == src) {
        return;
    }
    store_free(dst);
    if (src->count == 0) {
        return;
    }
    dst->items = (Task *)malloc(sizeof(Task) * (size_t)src->count);
    if (dst->items == NULL) {
        return;
    }
    memcpy(dst->items, src->items, sizeof(Task) * (size_t)src->count);
    dst->count = src->count;
    dst->capacity = src->count;
}

void task_render(const Task *task, char *out, size_t size) {
    snprintf(out, size, "T %s %s %d %d %d", task->task_id, task->category,
             task->priority, task->duration, task->start);
}
