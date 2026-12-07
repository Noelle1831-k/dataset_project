#include "app.h"

int query_range_stats(const Store *store, int r1, int c1, int r2, int c2,
                      int *count, int *total, int *smallest, int *largest) {
    if (!store_in_bounds(store, r1, c1) || !store_in_bounds(store, r2, c2)) {
        return 0;
    }
    int top = r1 < r2 ? r1 : r2;
    int bottom = r1 > r2 ? r1 : r2;
    int left = c1 < c2 ? c1 : c2;
    int right = c1 > c2 ? c1 : c2;
    *count = 0;
    *total = 0;
    *smallest = 0;
    *largest = 0;
    for (int r = top; r <= bottom; r += 1) {
        for (int c = left; c <= right; c += 1) {
            int value = store_get(store, r, c);
            if (value == 0) {
                continue;
            }
            *count += 1;
            *total += value;
            if (*smallest == 0 || value < *smallest) {
                *smallest = value;
            }
            if (value > *largest) {
                *largest = value;
            }
        }
    }
    return 1;
}

int query_next_value(const Store *store) {
    if (store->path_len == 0) {
        return 1;
    }
    Pos last = store->path[store->path_len - 1];
    int value = store_get(store, last.r, last.c) + 1;
    if (value > store->target) {
        return 0;
    }
    return value;
}

int query_collect_candidates(const Store *store, Candidate *out, int max_count) {
    int expected = query_next_value(store);
    int count = 0;
    if (expected == 0) {
        return count;
    }
    for (int r = 1; r <= store->rows; r += 1) {
        for (int c = 1; c <= store->cols; c += 1) {
            if (store_get(store, r, c) != expected) {
                continue;
            }
            if (store_path_contains(store, r, c)) {
                continue;
            }
            if (count >= max_count) {
                return count;
            }
            Candidate cell = {0, r, c, expected, 0, 0};
            out[count] = cell;
            count += 1;
        }
    }
    return count;
}

int query_mobility(const Store *store, int r, int c, int following) {
    if (following <= 0 || following > store->target) {
        return 0;
    }
    int count = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int index = 0; index < 4; index += 1) {
        int nr = r + dr[index];
        int nc = c + dc[index];
        if (!store_in_bounds(store, nr, nc)) {
            continue;
        }
        if (store_path_contains(store, nr, nc)) {
            continue;
        }
        if (store_get(store, nr, nc) == following) {
            count += 1;
        }
    }
    return count;
}

int query_count_occupied(const Store *store) {
    int count = 0;
    for (int r = 1; r <= store->rows; r += 1) {
        for (int c = 1; c <= store->cols; c += 1) {
            if (store_get(store, r, c) > 0) {
                count += 1;
            }
        }
    }
    return count;
}
