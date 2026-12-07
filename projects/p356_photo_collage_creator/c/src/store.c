#include "app.h"

static int compare_tile_id(const void *left, const void *right) {
    const Tile *a = (const Tile *)left;
    const Tile *b = (const Tile *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int store_has_canvas(const Store *store) {
    return store->active;
}

void store_reset(Store *store, int width, int height, int background) {
    store->active = 1;
    store->width = width;
    store->height = height;
    store->background = background;
    store->count = 0;
}

Tile *store_find(Store *store, int tile_id) {
    int index = 0;
    while (index < store->count) {
        if (store->tiles[index].id == tile_id) {
            return &store->tiles[index];
        }
        index += 1;
    }
    return NULL;
}

const Tile *store_find_const(const Store *store, int tile_id) {
    int index = 0;
    while (index < store->count) {
        if (store->tiles[index].id == tile_id) {
            return &store->tiles[index];
        }
        index += 1;
    }
    return NULL;
}

int store_insert(Store *store, const Tile *tile) {
    if (store_find(store, tile->id) != NULL) {
        return 0;
    }
    if (store->count >= MAX_TILES) {
        return 0;
    }
    store->tiles[store->count] = *tile;
    store->count += 1;
    return 1;
}

int store_replace(Store *store, const Tile *tile) {
    Tile *target = store_find(store, tile->id);
    if (target == NULL) {
        return 0;
    }
    *target = *tile;
    return 1;
}

int store_erase(Store *store, int tile_id) {
    int index = 0;
    while (index < store->count) {
        if (store->tiles[index].id == tile_id) {
            int cursor = index + 1;
            while (cursor < store->count) {
                store->tiles[cursor - 1] = store->tiles[cursor];
                cursor += 1;
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

void store_all_tiles(const Store *store, Tile *out, int *out_count) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->tiles[index];
        index += 1;
    }
    *out_count = store->count;
    qsort(out, (size_t)store->count, sizeof(Tile), compare_tile_id);
}

void effective_size(const Tile *tile, long long *outer_width,
                    long long *outer_height) {
    long long rotated_width = tile->w;
    long long rotated_height = tile->h;
    if (tile->rot % 180 != 0) {
        rotated_width = tile->h;
        rotated_height = tile->w;
    }
    *outer_width = rotated_width + 2LL * tile->border;
    *outer_height = rotated_height + 2LL * tile->border;
}

long long tile_area(const Tile *tile) {
    long long outer_width = 0;
    long long outer_height = 0;
    effective_size(tile, &outer_width, &outer_height);
    return outer_width * outer_height;
}

void tile_footprint(const Tile *tile, long long *left, long long *top,
                    long long *right, long long *bottom) {
    long long outer_width = 0;
    long long outer_height = 0;
    effective_size(tile, &outer_width, &outer_height);
    *left = tile->x;
    *top = tile->y;
    *right = tile->x + outer_width;
    *bottom = tile->y + outer_height;
}
