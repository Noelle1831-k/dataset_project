#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->nextId = 1;
}

void cond_free(Condition *cond) {
    if (cond->logs != NULL) {
        free(cond->logs);
    }
    cond->logs = NULL;
    cond->logCount = 0;
    cond->logCap = 0;
}

void cond_copy(Condition *dst, const Condition *src) {
    dst->id = src->id;
    strcpy(dst->name, src->name);
    dst->severity = src->severity;
    dst->duration = src->duration;
    strcpy(dst->symptom, src->symptom);
    dst->status = src->status;
    dst->logCount = src->logCount;
    dst->logCap = src->logCount;
    dst->logs = NULL;
    if (src->logCount > 0) {
        dst->logs = (LogEntry *)malloc(sizeof(LogEntry) * (size_t)src->logCount);
        if (dst->logs != NULL) {
            memcpy(dst->logs, src->logs, sizeof(LogEntry) * (size_t)src->logCount);
        }
    }
}

int store_find(Store *store, int cid) {
    int left = 0;
    int right = store->count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (store->items[mid].id == cid) {
            return mid;
        }
        if (store->items[mid].id < cid) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int store_name_taken(Store *store, const char *name) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

int store_insert(Store *store, const Condition *src) {
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    if (store->count >= store->cap) {
        int nextCap = store->cap == 0 ? 8 : store->cap * 2;
        Condition *grown = (Condition *)realloc(store->items, sizeof(Condition) * (size_t)nextCap);
        if (grown == NULL) {
            return 0;
        }
        store->items = grown;
        store->cap = nextCap;
    }
    cond_copy(&store->items[store->count], src);
    store->count += 1;
    if (src->id >= store->nextId) {
        store->nextId = src->id + 1;
    }
    return 1;
}

int store_remove(Store *store, int cid) {
    int idx = store_find(store, cid);
    if (idx < 0) {
        return 0;
    }
    cond_free(&store->items[idx]);
    for (int i = idx; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return 1;
}

void store_reset(Store *store) {
    for (int i = 0; i < store->count; i += 1) {
        cond_free(&store->items[i]);
    }
    if (store->items != NULL) {
        free(store->items);
    }
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->nextId = 1;
}

Snapshot snapshot_make(Store *store) {
    Snapshot snap;
    snap.count = store->count;
    snap.nextId = store->nextId;
    snap.items = NULL;
    if (store->count > 0) {
        snap.items = (Condition *)malloc(sizeof(Condition) * (size_t)store->count);
        if (snap.items == NULL) {
            snap.count = 0;
            return snap;
        }
        for (int i = 0; i < store->count; i += 1) {
            cond_copy(&snap.items[i], &store->items[i]);
        }
    }
    return snap;
}

void snapshot_free(Snapshot *snap) {
    for (int i = 0; i < snap->count; i += 1) {
        cond_free(&snap->items[i]);
    }
    if (snap->items != NULL) {
        free(snap->items);
    }
    snap->items = NULL;
    snap->count = 0;
}

void store_restore(Store *store, const Snapshot *snap) {
    store_reset(store);
    if (snap->count > 0) {
        store->items = (Condition *)malloc(sizeof(Condition) * (size_t)snap->count);
        if (store->items == NULL) {
            return;
        }
        store->cap = snap->count;
        for (int i = 0; i < snap->count; i += 1) {
            cond_copy(&store->items[i], &snap->items[i]);
        }
        store->count = snap->count;
    }
    store->nextId = snap->nextId;
}
