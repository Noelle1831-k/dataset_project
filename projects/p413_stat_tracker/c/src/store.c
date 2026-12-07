#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_reset(Store *store) {
    store->count = 0;
}

int store_reserve(Store *store, int needed) {
    int next;
    Player *grown;
    if (needed <= store->capacity) {
        return 1;
    }
    next = store->capacity > 0 ? store->capacity * 2 : 4;
    while (next < needed) {
        next = next * 2;
    }
    grown = (Player *)realloc(store->items, (size_t)next * sizeof(Player));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->capacity = next;
    return 1;
}

int store_index(const Store *store, int player_id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (store->items[middle].id == player_id) {
            return middle;
        }
        if (store->items[middle].id < player_id) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

int store_add(Store *store, int player_id, const char *name,
              long long goals, long long assists, long long saves) {
    int position;
    Player player;
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    position = store->count;
    while (position > 0 && store->items[position - 1].id > player_id) {
        store->items[position] = store->items[position - 1];
        position -= 1;
    }
    player.id = player_id;
    memcpy(player.name, name, strlen(name) + 1);
    player.goals = goals;
    player.assists = assists;
    player.saves = saves;
    store->items[position] = player;
    store->count += 1;
    return 1;
}

int store_update(Store *store, int player_id, long long goals,
                 long long assists, long long saves) {
    int index = store_index(store, player_id);
    if (index < 0) {
        return 0;
    }
    store->items[index].goals = goals;
    store->items[index].assists = assists;
    store->items[index].saves = saves;
    return 1;
}

int store_remove(Store *store, int player_id) {
    int index = store_index(store, player_id);
    if (index < 0) {
        return 0;
    }
    if (index + 1 < store->count) {
        memmove(&store->items[index], &store->items[index + 1],
                (size_t)(store->count - index - 1) * sizeof(Player));
    }
    store->count -= 1;
    return 1;
}

int store_snapshot(const Store *store, Snapshot *out) {
    out->count = store->count;
    out->items = NULL;
    if (store->count == 0) {
        return 1;
    }
    out->items = (Player *)malloc((size_t)store->count * sizeof(Player));
    if (out->items == NULL) {
        out->count = 0;
        return 0;
    }
    memcpy(out->items, store->items, (size_t)store->count * sizeof(Player));
    return 1;
}

void store_restore(Store *store, const Snapshot *snapshot) {
    if (snapshot->count > 0) {
        store_reserve(store, snapshot->count);
        memcpy(store->items, snapshot->items,
               (size_t)snapshot->count * sizeof(Player));
    }
    store->count = snapshot->count;
}
