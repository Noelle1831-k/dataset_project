#include "app.h"

const char *mutate_add(Store *store, History *history, int mode, const char *src, const char *dst, long long dist, long long dur, int *out_id) {
    if (store_size(store) >= CAPACITY) {
        return "ERR CAPACITY";
    }
    Leg *leg = store_alloc(store, mode, src, dst, dist, dur);
    if (leg == NULL) {
        return "ERR CAPACITY";
    }
    history_record_add(history, leg);
    *out_id = leg->id;
    return NULL;
}

const char *mutate_update(Store *store, History *history, int leg_id, long long dist, long long dur, int *out_id) {
    Leg *leg = store_find(store, leg_id);
    if (leg == NULL) {
        return "ERR NOT_FOUND";
    }
    history_record_update(history, leg);
    leg->dist = dist;
    leg->dur = dur;
    *out_id = leg_id;
    return NULL;
}

const char *mutate_delete(Store *store, History *history, int leg_id, int *out_id) {
    Leg *leg = store_find(store, leg_id);
    if (leg == NULL) {
        return "ERR NOT_FOUND";
    }
    history_record_delete(history, leg);
    store_drop(store, leg_id);
    *out_id = leg_id;
    return NULL;
}
