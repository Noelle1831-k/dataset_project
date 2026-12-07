#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->revision = 0;
}

int store_find(Store *store, const char *name) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->vars[i].name, name) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

bool store_get(Store *store, const char *name, long long *out) {
    int idx = store_find(store, name);
    if (idx < 0) {
        return false;
    }
    *out = store->vars[idx].value;
    return true;
}

bool store_put(Store *store, const char *name, long long value) {
    if (!is_name(name)) {
        return false;
    }
    if (value > VALUE_LIMIT || value < -VALUE_LIMIT) {
        return false;
    }
    int idx = store_find(store, name);
    if (idx >= 0) {
        store->vars[idx].value = value;
        store->revision += 1;
        return true;
    }
    if (store->count >= MAX_VARS) {
        return false;
    }
    Variable *slot = &store->vars[store->count];
    strncpy(slot->name, name, (size_t)NAME_LIMIT);
    slot->name[NAME_LIMIT] = '\0';
    slot->value = value;
    store->count += 1;
    store->revision += 1;
    return true;
}

bool store_remove(Store *store, const char *name) {
    int idx = store_find(store, name);
    if (idx < 0) {
        return false;
    }
    int i = idx;
    while (i + 1 < store->count) {
        store->vars[i] = store->vars[i + 1];
        i += 1;
    }
    store->count -= 1;
    store->revision += 1;
    return true;
}
