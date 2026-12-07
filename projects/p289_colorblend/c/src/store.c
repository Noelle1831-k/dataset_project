#include "app.h"

static int compare_stop(const void *left, const void *right) {
    const Stop *first = (const Stop *)left;
    const Stop *second = (const Stop *)right;
    if (first->pos != second->pos) {
        return first->pos < second->pos ? -1 : 1;
    }
    return strcmp(first->sid, second->sid);
}

void store_init(Store *store) {
    store->count = 0;
}

void store_copy(const Store *source, Store *target) {
    target->count = source->count;
    for (int index = 0; index < source->count; index++) {
        target->items[index] = source->items[index];
    }
}

int store_find(const Store *store, const char *sid) {
    for (int index = 0; index < store->count; index++) {
        if (strcmp(store->items[index].sid, sid) == 0) {
            return index;
        }
    }
    return -1;
}

bool store_add(Store *store, const Stop *stop) {
    if (store->count >= MAX_STOPS || store_find(store, stop->sid) >= 0) {
        return false;
    }
    store->items[store->count] = *stop;
    store->count++;
    return true;
}

bool store_remove(Store *store, const char *sid) {
    int index = store_find(store, sid);
    if (index < 0) {
        return false;
    }
    for (int cursor = index; cursor + 1 < store->count; cursor++) {
        store->items[cursor] = store->items[cursor + 1];
    }
    store->count--;
    return true;
}

void store_ordered(const Store *store, Stop *result, int *count) {
    for (int index = 0; index < store->count; index++) {
        result[index] = store->items[index];
    }
    qsort(result, (size_t)store->count, sizeof(Stop), compare_stop);
    *count = store->count;
}
