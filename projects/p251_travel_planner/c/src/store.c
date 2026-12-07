#include "app.h"

void store_init(Store *store) {
    store->legs = NULL;
    store->count = 0;
    store->capacity = 0;
    store->hist_count = 0;
}

void store_free(Store *store) {
    free(store->legs);
    store->legs = NULL;
    store->count = 0;
    store->capacity = 0;
}

bool store_has(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->legs[i].id, id) == 0) {
            return true;
        }
    }
    return false;
}

Leg *store_get(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->legs[i].id, id) == 0) {
            return &store->legs[i];
        }
    }
    return NULL;
}

static bool store_reserve(Store *store, int wanted) {
    if (wanted <= store->capacity) {
        return true;
    }
    int next = store->capacity == 0 ? 8 : store->capacity;
    while (next < wanted) {
        next *= 2;
    }
    Leg *grown = (Leg *)realloc(store->legs, sizeof(Leg) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    store->legs = grown;
    store->capacity = next;
    return true;
}

bool store_put(Store *store, const Leg *leg) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->legs[i].id, leg->id) == 0) {
            store->legs[i] = *leg;
            return true;
        }
    }
    if (!store_reserve(store, store->count + 1)) {
        return false;
    }
    store->legs[store->count] = *leg;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->legs[i].id, id) != 0) {
            continue;
        }
        for (int j = i; j + 1 < store->count; j += 1) {
            store->legs[j] = store->legs[j + 1];
        }
        store->count -= 1;
        return true;
    }
    return false;
}

static int compare_id(const void *left, const void *right) {
    const Leg *a = (const Leg *)left;
    const Leg *b = (const Leg *)right;
    return strcmp(a->id, b->id);
}

Leg *store_all(Store *store, int *out_count) {
    int count = store->count;
    Leg *copy = (Leg *)malloc(sizeof(Leg) * (size_t)(count > 0 ? count : 1));
    if (copy == NULL) {
        *out_count = 0;
        return NULL;
    }
    for (int i = 0; i < count; i += 1) {
        copy[i] = store->legs[i];
    }
    qsort(copy, (size_t)count, sizeof(Leg), compare_id);
    *out_count = count;
    return copy;
}
