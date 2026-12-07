#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    for (int i = 0; i < MAX_VARS; i += 1) {
        store->items[i].name[0] = '\0';
        store->items[i].value = 0;
    }
}

static int find_index(const Store *store, const char *name) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int store_size(const Store *store) {
    return store->count;
}

int store_contains(const Store *store, const char *name) {
    return find_index(store, name) >= 0;
}

int store_get(const Store *store, const char *name, long long *value) {
    int index = find_index(store, name);
    if (index < 0) {
        return 0;
    }
    *value = store->items[index].value;
    return 1;
}

int store_set(Store *store, const char *name, long long value) {
    int index = find_index(store, name);
    if (index < 0) {
        if (store->count >= MAX_VARS) {
            return 0;
        }
        index = store->count;
        snprintf(store->items[index].name, sizeof(store->items[index].name), "%s", name);
        store->count += 1;
    }
    store->items[index].value = value;
    return 1;
}

int store_delete(Store *store, const char *name) {
    int index = find_index(store, name);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    store->items[store->count].name[0] = '\0';
    store->items[store->count].value = 0;
    return 1;
}

long long store_total(const Store *store) {
    long long total = 0;
    for (int i = 0; i < store->count; i += 1) {
        total += store->items[i].value;
    }
    return total;
}

long long store_minimum(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    long long result = store->items[0].value;
    for (int i = 1; i < store->count; i += 1) {
        if (store->items[i].value < result) {
            result = store->items[i].value;
        }
    }
    return result;
}

long long store_maximum(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    long long result = store->items[0].value;
    for (int i = 1; i < store->count; i += 1) {
        if (store->items[i].value > result) {
            result = store->items[i].value;
        }
    }
    return result;
}
