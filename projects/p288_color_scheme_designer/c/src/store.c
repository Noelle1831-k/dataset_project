#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->hist_count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_has(const Store *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

Item *store_get(Store *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
        i += 1;
    }
    return NULL;
}

int store_insert(Store *store, const Item *item) {
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    if (store_has(store, item->id)) {
        Item *slot = store_get(store, item->id);
        *slot = *item;
        return 1;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *id, Item *removed) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            if (removed != NULL) {
                *removed = store->items[i];
            }
            int j = i;
            while (j + 1 < store->count) {
                store->items[j] = store->items[j + 1];
                j += 1;
            }
            store->count -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

int push_history(Store *store, const HistoryRecord *record) {
    if (store->hist_count >= MAX_HISTORY) {
        return 0;
    }
    store->history[store->hist_count] = *record;
    store->hist_count += 1;
    return 1;
}

int pop_history(Store *store, HistoryRecord *out) {
    if (store->hist_count <= 0) {
        return 0;
    }
    store->hist_count -= 1;
    *out = store->history[store->hist_count];
    return 1;
}

int can_add(const Store *store) {
    return store->count < MAX_ITEMS;
}

static int compare_ids(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

int sorted_ids(const Store *store, char ids[][ID_MAX + 1]) {
    int i = 0;
    while (i < store->count) {
        memset(ids[i], 0, ID_MAX + 1);
        strcpy(ids[i], store->items[i].id);
        i += 1;
    }
    if (store->count > 1) {
        qsort(ids, (size_t)store->count, ID_MAX + 1, compare_ids);
    }
    return store->count;
}
