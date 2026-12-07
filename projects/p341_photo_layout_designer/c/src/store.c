/* Tile store: entity container, lookup and canvas state. */

#include "app.h"

int tile_area(const Tile *tile) {
    return tile->w * tile->h;
}

int tile_outer_area(const Tile *tile) {
    return (tile->w + 2 * tile->border) * (tile->h + 2 * tile->border);
}

void store_init(Store *st) {
    st->cw = DEFAULT_CW;
    st->ch = DEFAULT_CH;
    st->count = 0;
}

int store_count(const Store *st) {
    return st->count;
}

Tile *store_find(Store *st, const char *tid) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->tiles[i].tid, tid) == 0) {
            return &st->tiles[i];
        }
        i += 1;
    }
    return NULL;
}

Tile *store_get(Store *st, const char *tid) {
    return store_find(st, tid);
}

int store_has(const Store *st, const char *tid) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->tiles[i].tid, tid) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int store_add(Store *st, const Tile *tile) {
    if (st->count >= TILE_MAX) {
        return 0;
    }
    st->tiles[st->count] = *tile;
    st->count += 1;
    return 1;
}

void store_drop(Store *st, const char *tid) {
    int pos = -1;
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->tiles[i].tid, tid) == 0) {
            pos = i;
            break;
        }
        i += 1;
    }
    if (pos < 0) {
        return;
    }
    i = pos;
    while (i + 1 < st->count) {
        st->tiles[i] = st->tiles[i + 1];
        i += 1;
    }
    st->count -= 1;
}

void store_put(Store *st, const Tile *tile) {
    Tile *slot = store_find(st, tile->tid);
    if (slot != NULL) {
        *slot = *tile;
        return;
    }
    store_add(st, tile);
}

int store_all(const Store *st, Tile *out, int max) {
    int i = 0;
    while (i < st->count && i < max) {
        out[i] = st->tiles[i];
        i += 1;
    }
    return i;
}

int store_sorted_list(const Store *st, Tile *out, int max) {
    int n = store_all(st, out, max);
    int i = 1;
    while (i < n) {
        Tile key = out[i];
        int j = i - 1;
        while (j >= 0) {
            if (out[j].z < key.z) {
                break;
            }
            if (out[j].z == key.z && strcmp(out[j].tid, key.tid) <= 0) {
                break;
            }
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
        i += 1;
    }
    return n;
}

void snapshot_of(const Store *st, const char *tid, Snapshot *out) {
    Tile *tile = store_find((Store *)st, tid);
    out->has = 0;
    if (tile != NULL) {
        out->has = 1;
        out->tile = *tile;
    }
}

int snapshot_empty(const Snapshot *snap) {
    return snap->has == 0;
}
