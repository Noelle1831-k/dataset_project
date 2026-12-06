#include "app.h"

static const char *const TERRAIN_NAMES[5] = {"PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"};
static const ll TERRAIN_TABLE[5][5] = {
    {10000, 10000, 10000, 10000, 10000},
    {8000, 6000, 15000, 12000, 9000},
    {7000, 13000, 8000, 14000, 10000},
    {6000, 5000, 7000, 9000, 7000},
    {5000, 16000, 6000, 16000, 8000},
};

static int terrain_index(const char *terrain) {
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(terrain, TERRAIN_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

bool terrain_valid(const char *terrain) {
    return terrain_index(terrain) >= 0;
}

void terrain_mods(const char *terrain, ll mods[5]) {
    int index = terrain_index(terrain);
    if (index < 0) {
        index = 0;
    }
    for (int slot = 0; slot < 5; slot += 1) {
        mods[slot] = TERRAIN_TABLE[index][slot];
    }
}

bool building_kind(const char *kind) {
    return strcmp(kind, "FARM") == 0 || strcmp(kind, "MINE") == 0 ||
           strcmp(kind, "MILL") == 0 || strcmp(kind, "BARRACKS") == 0;
}

void build_cost(const char *kind, ll *gold, ll *wood) {
    if (strcmp(kind, "FARM") == 0) {
        *gold = 10;
        *wood = 20;
    } else if (strcmp(kind, "MINE") == 0) {
        *gold = 15;
        *wood = 30;
    } else if (strcmp(kind, "MILL") == 0) {
        *gold = 20;
        *wood = 10;
    } else {
        *gold = 30;
        *wood = 40;
    }
}

bool unit_kind(const char *unit) {
    return strcmp(unit, "INF") == 0 || strcmp(unit, "ARCH") == 0 || strcmp(unit, "CAV") == 0;
}

void unit_cost(const char *unit, ll *gold, ll *food, ll *wood, ll *strength) {
    if (strcmp(unit, "INF") == 0) {
        *gold = 3;
        *food = 2;
        *wood = 1;
        *strength = 1;
    } else if (strcmp(unit, "ARCH") == 0) {
        *gold = 4;
        *food = 2;
        *wood = 3;
        *strength = 2;
    } else {
        *gold = 6;
        *food = 4;
        *wood = 2;
        *strength = 3;
    }
}

ll kingdom_score(const Kingdom *kingdom) {
    ll base = kingdom->gold / 10 + kingdom->food / 10 + kingdom->wood / 10;
    base += kingdom->army + kingdom->prestige;
    base += (kingdom->farms + kingdom->mines + kingdom->mills + kingdom->barracks) * 5;
    return base;
}

ll kingdom_defense(const Kingdom *kingdom) {
    ll mods[5];
    terrain_mods(kingdom->terrain, mods);
    return (kingdom->army * mods[3]) / 10000 + kingdom->barracks * 8 + kingdom->mills * 2;
}

int store_lower_bound(const Store *store, const char *id) {
    int low = 0;
    int high = store->count;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (strcmp(store->items[mid].id, id) < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

Kingdom *store_find(Store *store, const char *id) {
    int slot = store_lower_bound(store, id);
    if (slot >= store->count) {
        return NULL;
    }
    if (strcmp(store->items[slot].id, id) != 0) {
        return NULL;
    }
    return &store->items[slot];
}

const Kingdom *store_find_const(const Store *store, const char *id) {
    int slot = store_lower_bound(store, id);
    if (slot >= store->count) {
        return NULL;
    }
    if (strcmp(store->items[slot].id, id) != 0) {
        return NULL;
    }
    return &store->items[slot];
}

int store_put(Store *store, const Kingdom *kingdom) {
    int slot = store_lower_bound(store, kingdom->id);
    if (slot < store->count && strcmp(store->items[slot].id, kingdom->id) == 0) {
        store->items[slot] = *kingdom;
        return slot;
    }
    if (store->count >= MAX_KINGDOMS) {
        return -1;
    }
    for (int index = store->count; index > slot; index -= 1) {
        store->items[index] = store->items[index - 1];
    }
    store->items[slot] = *kingdom;
    store->count += 1;
    return slot;
}

void store_capture(const Store *store, Snapshot *snap) {
    snap->count = store->count;
    for (int index = 0; index < store->count; index += 1) {
        strcpy(snap->rows[index].id, store->items[index].id);
        snap->rows[index].state = store->items[index];
    }
    snap->tick = store->tick;
    snap->battles = store->battles;
    snap->conquests = store->conquests;
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    for (int index = 0; index < snap->count; index += 1) {
        store->items[index] = snap->rows[index].state;
    }
    store->tick = snap->tick;
    store->battles = snap->battles;
    store->conquests = snap->conquests;
}
