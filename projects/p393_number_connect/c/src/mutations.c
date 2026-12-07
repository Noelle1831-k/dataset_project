#include "app.h"

const char *apply_set(Store *store, History *hist, int r, int c, int value) {
    if (!store->initialized) {
        return "ERR NO_INIT";
    }
    if (!store_in_bounds(store, r, c)) {
        return "ERR RANGE";
    }
    if (store_path_contains(store, r, c)) {
        return "ERR IN_PATH";
    }
    if (value < 0 || value > store->target) {
        return "ERR RANGE";
    }
    int old_value = store_get(store, r, c);
    if (value == 0 && old_value == 0) {
        return "ERR NOT_FOUND";
    }
    if (!history_can_push(hist)) {
        return "ERR HISTORY_FULL";
    }
    store_put(store, r, c, value);
    history_record_set(hist, r, c, old_value);
    return NULL;
}

const char *apply_step(Store *store, History *hist, int r, int c) {
    if (!store->initialized) {
        return "ERR NO_INIT";
    }
    if (!store_in_bounds(store, r, c)) {
        return "ERR RANGE";
    }
    if (store->path_len >= store->target) {
        return "ERR COMPLETE";
    }
    int value = store_get(store, r, c);
    if (value == 0) {
        return "ERR NOT_FOUND";
    }
    if (store->path_len == 0) {
        if (value != 1) {
            return "ERR INVALID_MOVE";
        }
    } else {
        Pos last;
        store_path_last(store, &last);
        int distance = last.r - r;
        if (distance < 0) {
            distance = -distance;
        }
        int column_distance = last.c - c;
        if (column_distance < 0) {
            column_distance = -column_distance;
        }
        distance += column_distance;
        int expected = store_get(store, last.r, last.c) + 1;
        if (distance != 1 || value != expected) {
            return "ERR INVALID_MOVE";
        }
    }
    if (!history_can_push(hist)) {
        return "ERR HISTORY_FULL";
    }
    if (!store_push_path(store, r, c)) {
        return "ERR PATH_FULL";
    }
    history_record_step(hist, r, c, value);
    return NULL;
}
