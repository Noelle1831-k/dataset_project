#include "app.h"

static int compare_eid(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    if (a->eid < b->eid) {
        return -1;
    }
    if (a->eid > b->eid) {
        return 1;
    }
    return 0;
}

void store_init(Store *store) {
    store->count = 0;
    store->hist_count = 0;
    store->revision = 0;
}

Event *find_event(Store *store, int eid) {
    int i = 0;
    while (i < store->count) {
        if (store->events[i].eid == eid) {
            return &store->events[i];
        }
        i += 1;
    }
    return NULL;
}

int has_event(Store *store, int eid) {
    return find_event(store, eid) != NULL;
}

int insert_event(Store *store, const Event *event) {
    if (store->count >= MAX_EVENTS) {
        return 0;
    }
    store->events[store->count] = *event;
    store->count += 1;
    store->revision += 1;
    return 1;
}

void remove_event(Store *store, int eid) {
    int index = 0;
    while (index < store->count) {
        if (store->events[index].eid == eid) {
            int pos = index;
            while (pos + 1 < store->count) {
                store->events[pos] = store->events[pos + 1];
                pos += 1;
            }
            store->count -= 1;
            return;
        }
        index += 1;
    }
}

void replace_event(Store *store, const Event *event) {
    Event *existing = find_event(store, event->eid);
    if (existing == NULL) {
        insert_event(store, event);
        return;
    }
    *existing = *event;
    store->revision += 1;
}

int event_count(Store *store) {
    return store->count;
}

int collect_values(Store *store, Event *out) {
    int i = 0;
    while (i < store->count) {
        out[i] = store->events[i];
        i += 1;
    }
    if (i > 1) {
        qsort(out, (size_t)i, sizeof(Event), compare_eid);
    }
    return i;
}
