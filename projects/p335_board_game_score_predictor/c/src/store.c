#include "app.h"

void store_init(Store *store) {
    store->capacity = 0;
    store->initialized = 0;
    store->count = 0;
    store->players = NULL;
}

int store_reset(Store *store, int capacity) {
    Player *fresh = (Player *)malloc(sizeof(Player) * (size_t)capacity);
    if (fresh == NULL) {
        return 0;
    }
    free(store->players);
    store->players = fresh;
    store->capacity = capacity;
    store->initialized = 1;
    store->count = 0;
    return 1;
}

void store_free(Store *store) {
    free(store->players);
    store->players = NULL;
    store->capacity = 0;
    store->count = 0;
    store->initialized = 0;
}

int find_index(const Store *store, int pid) {
    for (int index = 0; index < store->count; ++index) {
        if (store->players[index].pid == pid) {
            return index;
        }
    }
    return -1;
}

Player *find_player(Store *store, int pid) {
    int index = find_index(store, pid);
    if (index < 0) {
        return NULL;
    }
    return &store->players[index];
}

int has_player(const Store *store, int pid) {
    return find_index(store, pid) >= 0;
}

int ensure_capacity(const Store *store) {
    return store->count < store->capacity;
}

void snapshot_player(Player *out, const Player *player) {
    *out = *player;
}

void restore_player(Store *store, int index, const Player *snapshot) {
    store->players[index] = *snapshot;
}

int remove_player(Store *store, int pid) {
    int index = find_index(store, pid);
    if (index < 0) {
        return 0;
    }
    for (int slot = index; slot + 1 < store->count; ++slot) {
        store->players[slot] = store->players[slot + 1];
    }
    store->count -= 1;
    return 1;
}

int total_games(const Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; ++index) {
        total += store->players[index].games;
    }
    return total;
}

int total_actual(const Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; ++index) {
        total += store->players[index].actual_sum;
    }
    return total;
}

int player_count(const Store *store) {
    return store->count;
}
