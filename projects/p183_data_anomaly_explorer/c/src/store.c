#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

static int store_find(const Store *store, const char *pid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, pid) == 0) {
            return i;
        }
    }
    return -1;
}

const Point *store_lookup(const Store *store, const char *pid) {
    int at = store_find(store, pid);
    if (at < 0) {
        return NULL;
    }
    return &store->items[at];
}

int store_insert(Store *store, const char *pid, const char *metric, long long value) {
    if (store->count >= MAX_POINTS) {
        return 0;
    }
    if (store_find(store, pid) >= 0) {
        return 0;
    }
    Point *slot = &store->items[store->count];
    strncpy(slot->id, pid, MAX_ID_LEN);
    slot->id[MAX_ID_LEN] = '\0';
    strncpy(slot->metric, metric, MAX_METRIC_LEN);
    slot->metric[MAX_METRIC_LEN] = '\0';
    slot->value = value;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *pid, Point *out) {
    int at = store_find(store, pid);
    if (at < 0) {
        return 0;
    }
    *out = store->items[at];
    for (int i = at; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return 1;
}

int store_overwrite(Store *store, const char *pid, long long value, long long *old_value) {
    int at = store_find(store, pid);
    if (at < 0) {
        return 0;
    }
    *old_value = store->items[at].value;
    store->items[at].value = value;
    return 1;
}

int store_collect(const Store *store, const char *metric, Point *out, int max_out) {
    int picked = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (picked >= max_out) {
            break;
        }
        if (strcmp(metric, "*") != 0 && strcmp(store->items[i].metric, metric) != 0) {
            continue;
        }
        out[picked] = store->items[i];
        picked += 1;
    }
    return picked;
}
