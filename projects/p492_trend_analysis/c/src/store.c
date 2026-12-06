#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->seq = 0;
}

void store_free(Store *store) {
    size_t idx = 0;
    while (idx < store->count) {
        free(store->items[idx]);
        idx += 1;
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->seq = 0;
}

static long long store_index(Store *store, const char *aid) {
    size_t idx = 0;
    while (idx < store->count) {
        if (strcmp(store->items[idx]->id, aid) == 0) {
            return (long long)idx;
        }
        idx += 1;
    }
    return -1;
}

Item *store_get(Store *store, const char *aid) {
    long long idx = store_index(store, aid);
    if (idx < 0) {
        return NULL;
    }
    return store->items[(size_t)idx];
}

int store_has(Store *store, const char *aid) {
    return store_index(store, aid) >= 0;
}

static int store_grow(Store *store) {
    if (store->count < store->cap) {
        return 1;
    }
    size_t next = store->cap == 0 ? 8 : store->cap * 2;
    Item **grown = (Item **)realloc(store->items, next * sizeof(Item *));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->cap = next;
    return 1;
}

Item *store_add(Store *store, const Item *item) {
    Item *copy = (Item *)malloc(sizeof(Item));
    if (copy == NULL) {
        return NULL;
    }
    *copy = *item;
    store->seq += 1;
    copy->seq = store->seq;
    long long found = store_index(store, item->id);
    if (found >= 0) {
        free(store->items[(size_t)found]);
        store->items[(size_t)found] = copy;
        return copy;
    }
    if (!store_grow(store)) {
        free(copy);
        return NULL;
    }
    store->items[store->count] = copy;
    store->count += 1;
    return copy;
}

Item *store_restore(Store *store, const Item *item) {
    Item *copy = (Item *)malloc(sizeof(Item));
    if (copy == NULL) {
        return NULL;
    }
    *copy = *item;
    long long found = store_index(store, item->id);
    if (found >= 0) {
        free(store->items[(size_t)found]);
        store->items[(size_t)found] = copy;
        return copy;
    }
    if (!store_grow(store)) {
        free(copy);
        return NULL;
    }
    store->items[store->count] = copy;
    store->count += 1;
    return copy;
}

int store_remove(Store *store, const char *aid) {
    long long found = store_index(store, aid);
    if (found < 0) {
        return 0;
    }
    size_t pos = (size_t)found;
    free(store->items[pos]);
    while (pos + 1 < store->count) {
        store->items[pos] = store->items[pos + 1];
        pos += 1;
    }
    store->count -= 1;
    return 1;
}

size_t all_items(Store *store, Item ***out) {
    if (store->count == 0) {
        *out = NULL;
        return 0;
    }
    Item **rows = (Item **)malloc(store->count * sizeof(Item *));
    if (rows == NULL) {
        *out = NULL;
        return 0;
    }
    size_t idx = 0;
    while (idx < store->count) {
        rows[idx] = store->items[idx];
        idx += 1;
    }
    *out = rows;
    return store->count;
}

size_t store_size(Store *store) {
    return store->count;
}

long long total_views(Store *store) {
    long long acc = 0;
    size_t idx = 0;
    while (idx < store->count) {
        acc = acc + store->items[idx]->views;
        idx += 1;
    }
    return acc;
}
