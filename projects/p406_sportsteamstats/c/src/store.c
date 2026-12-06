#include "app.h"

long long game_points(const Game *game) {
    return game->goals * 3;
}

void game_copy(Game *dst, const Game *src) {
    dst->gid = src->gid;
    snprintf(dst->team, TEAM_LEN, "%s", src->team);
    dst->goals = src->goals;
    dst->assists = src->assists;
    dst->shots = src->shots;
    dst->possession = src->possession;
}

void store_init(Store *store, int capacity) {
    store->capacity = capacity;
    store->count = 0;
    store->items = (Game *)malloc(sizeof(Game) * (size_t)capacity);
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
}

int store_index(Store *store, int gid) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].gid == gid) {
            return i;
        }
    }
    return -1;
}

Game *store_find(Store *store, int gid) {
    int index = store_index(store, gid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

int store_insert(Store *store, const Game *game) {
    if (store->count >= store->capacity) {
        return 0;
    }
    game_copy(&store->items[store->count], game);
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int gid, Game *out) {
    int index = store_index(store, gid);
    int i = 0;
    if (index < 0) {
        return 0;
    }
    game_copy(out, &store->items[index]);
    for (i = index; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return 1;
}

int store_replace(Store *store, const Game *game) {
    int index = store_index(store, game->gid);
    if (index < 0) {
        return 0;
    }
    game_copy(&store->items[index], game);
    return 1;
}

int store_size(const Store *store) {
    return store->count;
}
