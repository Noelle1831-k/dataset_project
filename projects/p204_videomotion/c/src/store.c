#include "app.h"

int event_duration(const Event *event) {
    return event->end - event->start;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_find_index(const Store *store, int ident) {
    int index = 0;
    while (index < store->count) {
        if (store->events[index].ident == ident) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Event *store_find(Store *store, int ident) {
    int index = store_find_index(store, ident);
    if (index < 0) {
        return NULL;
    }
    return &store->events[index];
}

bool store_add(Store *store, const Event *event) {
    if (store->count >= MAX_EVENTS) {
        return false;
    }
    if (store_find_index(store, event->ident) >= 0) {
        return false;
    }
    store->events[store->count] = *event;
    store->count += 1;
    return true;
}

bool store_replace(Store *store, const Event *event) {
    int index = store_find_index(store, event->ident);
    if (index < 0) {
        return false;
    }
    store->events[index] = *event;
    return true;
}

bool store_remove(Store *store, int ident) {
    int index = store_find_index(store, ident);
    if (index < 0) {
        return false;
    }
    int cursor = index;
    while (cursor + 1 < store->count) {
        store->events[cursor] = store->events[cursor + 1];
        cursor += 1;
    }
    store->count -= 1;
    return true;
}

static int compare_ident(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    if (a->ident != b->ident) {
        return a->ident < b->ident ? -1 : 1;
    }
    return 0;
}

int store_collect(Store *store, Event *out) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->events[index];
        index += 1;
    }
    qsort(out, (size_t)store->count, sizeof(Event), compare_ident);
    return store->count;
}
