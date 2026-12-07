#include "app.h"

void store_init(Store *store) {
    store->size = 0;
    store->next_id = 1;
}

int store_size(const Store *store) {
    return store->size;
}

Leg *store_find(Store *store, int leg_id) {
    for (int i = 0; i < store->size; i += 1) {
        if (store->legs[i].id == leg_id) {
            return &store->legs[i];
        }
    }
    return NULL;
}

Leg *store_alloc(Store *store, int mode, const char *src, const char *dst, long long dist, long long dur) {
    if (store->size >= CAPACITY) {
        return NULL;
    }
    Leg *leg = &store->legs[store->size];
    leg->id = store->next_id;
    leg->mode = mode;
    snprintf(leg->src, NAME_LEN, "%s", src);
    snprintf(leg->dst, NAME_LEN, "%s", dst);
    leg->dist = dist;
    leg->dur = dur;
    store->next_id += 1;
    store->size += 1;
    return leg;
}

bool store_drop(Store *store, int leg_id) {
    for (int i = 0; i < store->size; i += 1) {
        if (store->legs[i].id != leg_id) {
            continue;
        }
        int tail = store->size - i - 1;
        if (tail > 0) {
            memmove(&store->legs[i], &store->legs[i + 1], (size_t)tail * sizeof(Leg));
        }
        store->size -= 1;
        return true;
    }
    return false;
}

void store_restore(Store *store, const Leg *leg) {
    if (store->size >= CAPACITY) {
        return;
    }
    int pos = 0;
    while (pos < store->size && store->legs[pos].id < leg->id) {
        pos += 1;
    }
    int tail = store->size - pos;
    if (tail > 0) {
        memmove(&store->legs[pos + 1], &store->legs[pos], (size_t)tail * sizeof(Leg));
    }
    store->legs[pos] = *leg;
    store->size += 1;
}

int store_ordered(const Store *store, Leg *out, int cap) {
    int take = store->size < cap ? store->size : cap;
    for (int i = 0; i < take; i += 1) {
        out[i] = store->legs[i];
    }
    return take;
}

int store_by_mode(const Store *store, int mode, Leg *out, int cap) {
    int count = 0;
    for (int i = 0; i < store->size && count < cap; i += 1) {
        if (store->legs[i].mode == mode) {
            out[count] = store->legs[i];
            count += 1;
        }
    }
    return count;
}

bool store_touch(Store *store, int leg_id, long long dist, long long dur) {
    Leg *leg = store_find(store, leg_id);
    if (leg == NULL) {
        return false;
    }
    leg->dist = dist;
    leg->dur = dur;
    return true;
}
