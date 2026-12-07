#include "app.h"

void store_reset(Store *store, int rows, int cols, int target) {
    store->initialized = 1;
    store->rows = rows;
    store->cols = cols;
    store->target = target;
    store->path_len = 0;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            store->cells[r][c] = 0;
        }
    }
}

int store_in_bounds(const Store *store, int r, int c) {
    if (!store->initialized) {
        return 0;
    }
    return r >= 1 && r <= store->rows && c >= 1 && c <= store->cols;
}

int store_get(const Store *store, int r, int c) {
    if (!store_in_bounds(store, r, c)) {
        return 0;
    }
    return store->cells[r - 1][c - 1];
}

int store_put(Store *store, int r, int c, int value) {
    if (!store_in_bounds(store, r, c)) {
        return 0;
    }
    store->cells[r - 1][c - 1] = value;
    return 1;
}

int store_path_contains(const Store *store, int r, int c) {
    for (int index = 0; index < store->path_len; index += 1) {
        if (store->path[index].r == r && store->path[index].c == c) {
            return 1;
        }
    }
    return 0;
}

int store_path_last(const Store *store, Pos *out) {
    if (store->path_len == 0 || out == NULL) {
        return 0;
    }
    *out = store->path[store->path_len - 1];
    return 1;
}

int store_push_path(Store *store, int r, int c) {
    if (store->path_len >= MAX_CELLS) {
        return 0;
    }
    store->path[store->path_len].r = r;
    store->path[store->path_len].c = c;
    store->path_len += 1;
    return 1;
}

int store_pop_path(Store *store) {
    if (store->path_len == 0) {
        return 0;
    }
    store->path_len -= 1;
    return 1;
}

int store_path_sum(const Store *store) {
    int total = 0;
    for (int index = 0; index < store->path_len; index += 1) {
        total += store_get(store, store->path[index].r, store->path[index].c);
    }
    return total;
}
