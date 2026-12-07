#include "app.h"

bool same_cell(const Coord *a, const Coord *b) {
    return a->r == b->r && a->c == b->c;
}

bool duplicate_cell(const Coord coords[], int count) {
    int i;
    for (i = 0; i < count; i += 1) {
        int j;
        for (j = 0; j < i; j += 1) {
            if (same_cell(&coords[i], &coords[j])) {
                return true;
            }
        }
    }
    return false;
}

bool gap_cell(const Coord coords[], int count) {
    int i;
    for (i = 1; i < count; i += 1) {
        int dr = coords[i - 1].r - coords[i].r;
        if (dr < 0) {
            dr = -dr;
        }
        int dc = coords[i - 1].c - coords[i].c;
        if (dc < 0) {
            dc = -dc;
        }
        if (dr + dc != 1) {
            return true;
        }
    }
    return false;
}

void apply_node(Store *store, long long color, long long r, long long c) {
    if (!color_ok(color)) {
        printf("ERR COLOR\n");
        return;
    }
    if (!cell_ok(store->rows, store->cols, r, c)) {
        printf("ERR RANGE\n");
        return;
    }
    int row = (int)r;
    int col = (int)c;
    if (store_get(store, row, col) != 0) {
        printf("ERR OCCUPIED\n");
        return;
    }
    int hue = (int)color;
    if (store_anchor_count(store, hue) >= 2) {
        printf("ERR LIMIT\n");
        return;
    }
    if (!store_add_anchor(store, hue, row, col)) {
        printf("ERR LIMIT\n");
        return;
    }
    store_put(store, row, col, hue);
    history_push_node(store, hue, row, col);
    int count = store_anchor_count(store, hue);
    printf("OK NODE %d %d %d %d\n", hue, row, col, count);
}

void apply_link(Store *store, long long color, const Coord coords[],
                int count) {
    if (!color_ok(color)) {
        printf("ERR COLOR\n");
        return;
    }
    if (count < 2 || count > MAX_PATH) {
        printf("ERR RANGE\n");
        return;
    }
    int i;
    for (i = 0; i < count; i += 1) {
        if (!cell_ok(store->rows, store->cols, coords[i].r, coords[i].c)) {
            printf("ERR RANGE\n");
            return;
        }
    }
    int hue = (int)color;
    if (store_anchor_count(store, hue) != 2) {
        printf("ERR ANCHOR\n");
        return;
    }
    if (store_has_link(store, hue)) {
        printf("ERR EXISTS\n");
        return;
    }
    if (duplicate_cell(coords, count)) {
        printf("ERR DUPCOORD\n");
        return;
    }
    if (gap_cell(coords, count)) {
        printf("ERR GAP\n");
        return;
    }
    Coord ends[2];
    int end_count = store_anchors_of(store, hue, ends);
    bool forward = end_count == 2 &&
                   same_cell(&coords[0], &ends[0]) &&
                   same_cell(&coords[count - 1], &ends[1]);
    bool backward = end_count == 2 &&
                    same_cell(&coords[0], &ends[1]) &&
                    same_cell(&coords[count - 1], &ends[0]);
    if (!forward && !backward) {
        printf("ERR ENDPOINT\n");
        return;
    }
    for (i = 0; i < count; i += 1) {
        int current = store_get(store, coords[i].r, coords[i].c);
        if (current != 0 && current != hue) {
            printf("ERR BLOCKED\n");
            return;
        }
    }
    int prev[MAX_PATH];
    for (i = 0; i < count; i += 1) {
        prev[i] = store_get(store, coords[i].r, coords[i].c);
    }
    for (i = 0; i < count; i += 1) {
        store_put(store, coords[i].r, coords[i].c, hue);
    }
    store_set_link(store, hue, coords, count);
    history_push_link(store, hue, coords, prev, count);
    int added = 100 + 10 * (count - 2);
    printf("OK LINK %d %d %d\n", hue, count, added);
}
