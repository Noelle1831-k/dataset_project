#include "app.h"

Store *store_new(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    return store;
}

void store_free(Store *store) {
    free(store);
}

Level *store_find(Store *store, const char *ident) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->levels[index].id, ident) == 0) {
            return &store->levels[index];
        }
    }
    return NULL;
}

int store_count(Store *store) {
    return store->count;
}

int store_add(Store *store, const char *ident, int rows, int cols,
              char *cells[]) {
    if (store->count >= MAX_LEVELS) {
        return 2;
    }
    int players = 0;
    int exits = 0;
    int px = 0;
    int py = 0;
    int y;
    int x;
    for (y = 0; y < rows; y += 1) {
        for (x = 0; x < cols; x += 1) {
            char ch = cells[y][x];
            if (ch == 'P') {
                players += 1;
                px = x;
                py = y;
            } else if (ch == 'E') {
                exits += 1;
            }
        }
    }
    if (players != 1 || exits != 1) {
        return 1;
    }
    Level *level = &store->levels[store->count];
    memset(level, 0, sizeof(Level));
    snprintf(level->id, ID_SIZE, "%s", ident);
    level->rows = rows;
    level->cols = cols;
    for (y = 0; y < rows; y += 1) {
        snprintf(level->grid[y], MAX_DIM + 1, "%s", cells[y]);
    }
    level->px = px;
    level->py = py;
    level->status = 0;
    store->count += 1;
    return 0;
}

int store_delete(Store *store, const char *ident) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->levels[index].id, ident) == 0) {
            int remaining = store->count - index - 1;
            if (remaining > 0) {
                memmove(&store->levels[index], &store->levels[index + 1],
                        (size_t)remaining * sizeof(Level));
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}
