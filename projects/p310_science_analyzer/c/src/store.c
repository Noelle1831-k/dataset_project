#include "app.h"

int store_find(Store *store, const char *ident) {
    int i;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].ident, ident) == 0) {
            return i;
        }
    }
    return -1;
}

bool store_add(Store *store, const Item *item) {
    if (store->count >= MAX_ITEMS) {
        return false;
    }
    if (store_find(store, item->ident) >= 0) {
        return false;
    }
    store->items[store->count] = *item;
    store->count++;
    return true;
}

bool store_remove(Store *store, const char *ident, Item *removed) {
    int index = store_find(store, ident);
    if (index < 0) {
        return false;
    }
    *removed = store->items[index];
    int i;
    for (i = index; i + 1 < store->count; i++) {
        store->items[i] = store->items[i + 1];
    }
    store->count--;
    return true;
}

bool store_update(Store *store, const char *ident, long long value, long long *old_value) {
    int index = store_find(store, ident);
    if (index < 0) {
        return false;
    }
    *old_value = store->items[index].value;
    store->items[index].value = value;
    return true;
}

void store_restore(Store *store, const Item *item) {
    if (store->count < MAX_ITEMS) {
        store->items[store->count] = *item;
        store->count++;
    }
}

int store_for_metric(Store *store, const char *metric, Item **out, int cap) {
    int found = 0;
    int i;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].metric, metric) == 0) {
            if (found < cap) {
                out[found] = &store->items[i];
            }
            found++;
        }
    }
    return found;
}

static int compare_names(const void *left, const void *right) {
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

int store_metrics(Store *store, char names[][MAX_METRIC_LEN + 1], int cap) {
    int count = 0;
    int i;
    for (i = 0; i < store->count; i++) {
        int seen = 0;
        int j;
        for (j = 0; j < count; j++) {
            if (strcmp(names[j], store->items[i].metric) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen && count < cap) {
            strcpy(names[count], store->items[i].metric);
            count++;
        }
    }
    if (count > 1) {
        qsort(names[0], (size_t)count, sizeof(names[0]), compare_names);
    }
    return count;
}

int store_size(Store *store) {
    return store->count;
}
