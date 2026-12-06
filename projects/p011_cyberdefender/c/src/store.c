#include "app.h"

void store_init(Store *store) {
    store->n = 0;
    store->limit = MAX_EVENTS;
}

Event *store_get(Store *store, const char *eid) {
    int i = 0;
    for (i = 0; i < store->n; i += 1) {
        if (strcmp(store->events[i].eid, eid) == 0) {
            return &store->events[i];
        }
    }
    return NULL;
}

static void event_copy(Event *dst, const Event *src) {
    int t = 0;
    memcpy(dst, src, sizeof(Event));
    dst->tag_n = src->tag_n;
    for (t = 0; t < src->tag_n && t < MAX_TAGS; t += 1) {
        memcpy(dst->tags[t], src->tags[t], MAX_TAG);
    }
}

void store_add(Store *store, const Event *ev) {
    if (store->n >= MAX_EVENTS) {
        return;
    }
    event_copy(&store->events[store->n], ev);
    store->n += 1;
}

int store_remove(Store *store, const char *eid) {
    int i = 0;
    for (i = 0; i < store->n; i += 1) {
        if (strcmp(store->events[i].eid, eid) == 0) {
            int j = i;
            for (j = i; j < store->n - 1; j += 1) {
                store->events[j] = store->events[j + 1];
            }
            store->n -= 1;
            return 1;
        }
    }
    return 0;
}

int store_total(const Store *store) {
    return store->n;
}
