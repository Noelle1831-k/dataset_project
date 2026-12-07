#include "app.h"

void kingdom_init(Kingdom *realm, const char *kid, long long gold,
                  long long food, long long wood, long long stone) {
    memset(realm, 0, sizeof(Kingdom));
    snprintf(realm->kid, sizeof(realm->kid), "%s", kid);
    realm->gold = gold;
    realm->food = food;
    realm->wood = wood;
    realm->stone = stone;
    realm->territory = 1;
}

long long kingdom_army(const Kingdom *realm) {
    return realm->infantry + realm->archer + realm->cavalry;
}

long long kingdom_buildings(const Kingdom *realm) {
    return realm->farms + realm->mines + realm->lumberyards
        + realm->barracks + realm->walls;
}

long long kingdom_techs(const Kingdom *realm) {
    return realm->agriculture + realm->metallurgy + realm->logistics;
}

long long kingdom_army_cap(const Kingdom *realm) {
    return 20 + 10 * realm->barracks + 5 * realm->walls
        + 5 * realm->logistics;
}

long long kingdom_building_count(const Kingdom *realm, const char *name) {
    if (strcmp(name, "farm") == 0) {
        return realm->farms;
    }
    if (strcmp(name, "mine") == 0) {
        return realm->mines;
    }
    if (strcmp(name, "lumberyard") == 0) {
        return realm->lumberyards;
    }
    if (strcmp(name, "barracks") == 0) {
        return realm->barracks;
    }
    if (strcmp(name, "wall") == 0) {
        return realm->walls;
    }
    return 0;
}

void kingdom_add_building(Kingdom *realm, const char *name, long long qty) {
    if (strcmp(name, "farm") == 0) {
        realm->farms += qty;
    } else if (strcmp(name, "mine") == 0) {
        realm->mines += qty;
    } else if (strcmp(name, "lumberyard") == 0) {
        realm->lumberyards += qty;
    } else if (strcmp(name, "barracks") == 0) {
        realm->barracks += qty;
    } else if (strcmp(name, "wall") == 0) {
        realm->walls += qty;
    }
}

long long kingdom_unit_count(const Kingdom *realm, const char *name) {
    if (strcmp(name, "infantry") == 0) {
        return realm->infantry;
    }
    if (strcmp(name, "archer") == 0) {
        return realm->archer;
    }
    if (strcmp(name, "cavalry") == 0) {
        return realm->cavalry;
    }
    return 0;
}

void kingdom_add_units(Kingdom *realm, const char *name, long long qty) {
    if (strcmp(name, "infantry") == 0) {
        realm->infantry += qty;
    } else if (strcmp(name, "archer") == 0) {
        realm->archer += qty;
    } else if (strcmp(name, "cavalry") == 0) {
        realm->cavalry += qty;
    }
}

long long kingdom_remove_units(Kingdom *realm, const char *name,
                               long long qty) {
    if (qty <= 0) {
        return 0;
    }
    long long take = qty;
    long long have = kingdom_unit_count(realm, name);
    if (take > have) {
        take = have;
    }
    if (strcmp(name, "infantry") == 0) {
        realm->infantry -= take;
    } else if (strcmp(name, "archer") == 0) {
        realm->archer -= take;
    } else if (strcmp(name, "cavalry") == 0) {
        realm->cavalry -= take;
    }
    return take;
}

Kingdom *store_find(Store *store, const char *kid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->realms[i].kid, kid) == 0) {
            return &store->realms[i];
        }
    }
    return NULL;
}

bool store_has(const Store *store, const char *kid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->realms[i].kid, kid) == 0) {
            return true;
        }
    }
    return false;
}

long long store_count(const Store *store) {
    return (long long)store->count;
}

bool store_add(Store *store, const Kingdom *realm) {
    if (store->count >= MAX_KINGDOMS) {
        return false;
    }
    if (store_has(store, realm->kid)) {
        return false;
    }
    store->realms[store->count] = *realm;
    store->count += 1;
    return true;
}

void store_snapshot(const Store *store, Snapshot *snap) {
    snap->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        snap->realms[i] = store->realms[i];
    }
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    for (int i = 0; i < snap->count; i += 1) {
        store->realms[i] = snap->realms[i];
    }
}
