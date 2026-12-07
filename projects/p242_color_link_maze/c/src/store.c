#include "app.h"

void store_init(Store *store) {
    store->rows = 0;
    store->cols = 0;
    store->inited = false;
    store->anchor_count = 0;
    store->history_count = 0;
    int i;
    for (i = 0; i <= MAX_COLOR; i += 1) {
        store->link_len[i] = 0;
    }
    for (i = 0; i < MAX_DIM * MAX_DIM; i += 1) {
        store->cells[i] = 0;
    }
}

void store_reset(Store *store, int rows, int cols) {
    store->rows = rows;
    store->cols = cols;
    store->inited = true;
    store->anchor_count = 0;
    store->history_count = 0;
    int i;
    for (i = 0; i < rows * cols; i += 1) {
        store->cells[i] = 0;
    }
    for (i = 0; i <= MAX_COLOR; i += 1) {
        store->link_len[i] = 0;
    }
}

int store_index(const Store *store, int r, int c) {
    return (r - 1) * store->cols + (c - 1);
}

int store_get(const Store *store, int r, int c) {
    return store->cells[store_index(store, r, c)];
}

void store_put(Store *store, int r, int c, int color) {
    store->cells[store_index(store, r, c)] = color;
}

int store_anchor_count(const Store *store, int color) {
    int total = 0;
    int i;
    for (i = 0; i < store->anchor_count; i += 1) {
        if (store->anchors[i].color == color) {
            total += 1;
        }
    }
    return total;
}

bool store_add_anchor(Store *store, int color, int r, int c) {
    if (store->anchor_count >= MAX_ANCHORS) {
        return false;
    }
    if (store_anchor_count(store, color) >= 2) {
        return false;
    }
    store->anchors[store->anchor_count].color = color;
    store->anchors[store->anchor_count].r = r;
    store->anchors[store->anchor_count].c = c;
    store->anchor_count += 1;
    return true;
}

bool store_remove_anchor(Store *store, int color, int r, int c) {
    int i;
    for (i = 0; i < store->anchor_count; i += 1) {
        Anchor *entry = &store->anchors[i];
        if (entry->color == color && entry->r == r && entry->c == c) {
            int j;
            for (j = i; j + 1 < store->anchor_count; j += 1) {
                store->anchors[j] = store->anchors[j + 1];
            }
            store->anchor_count -= 1;
            return true;
        }
    }
    return false;
}

int store_anchors_of(const Store *store, int color, Coord out[]) {
    int total = 0;
    int i;
    for (i = 0; i < store->anchor_count; i += 1) {
        if (store->anchors[i].color == color) {
            out[total].r = store->anchors[i].r;
            out[total].c = store->anchors[i].c;
            total += 1;
        }
    }
    return total;
}

bool store_has_link(const Store *store, int color) {
    return store->link_len[color] > 0;
}

void store_set_link(Store *store, int color, const Coord path[], int count) {
    int i;
    for (i = 0; i < count; i += 1) {
        store->links[color][i] = path[i];
    }
    store->link_len[color] = count;
}

void store_clear_link(Store *store, int color) {
    store->link_len[color] = 0;
}

int store_link_len(const Store *store, int color) {
    return store->link_len[color];
}

int store_covered(const Store *store) {
    int total = 0;
    int i;
    for (i = 0; i < store->rows * store->cols; i += 1) {
        if (store->cells[i] != 0) {
            total += 1;
        }
    }
    return total;
}

int store_color_cells(const Store *store, int color, Coord out[]) {
    int total = 0;
    int r;
    for (r = 1; r <= store->rows; r += 1) {
        int c;
        for (c = 1; c <= store->cols; c += 1) {
            if (store_get(store, r, c) == color) {
                out[total].r = r;
                out[total].c = c;
                total += 1;
            }
        }
    }
    return total;
}

void store_push_history(Store *store, const HistoryEntry *entry) {
    if (store->history_count >= MAX_PATH) {
        int i;
        for (i = 0; i + 1 < store->history_count; i += 1) {
            store->history[i] = store->history[i + 1];
        }
        store->history_count = MAX_PATH - 1;
    }
    store->history[store->history_count] = *entry;
    store->history_count += 1;
}

bool store_pop_history(Store *store, HistoryEntry *entry) {
    if (store->history_count <= 0) {
        return false;
    }
    store->history_count -= 1;
    *entry = store->history[store->history_count];
    return true;
}
