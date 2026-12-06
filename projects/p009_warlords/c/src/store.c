#include "app.h"

void store_init(World *world) {
    world->count = 0;
}

void store_clear(World *world) {
    world->count = 0;
}

void store_copy(World *target, const World *source) {
    *target = *source;
}

int store_find_index(const World *world, int province_id) {
    for (int index = 0; index < world->count; index += 1) {
        if (world->items[index].id == province_id) {
            return index;
        }
    }
    return -1;
}

Province *store_get(World *world, int province_id) {
    int index = store_find_index(world, province_id);
    if (index < 0) {
        return NULL;
    }
    return &world->items[index];
}

int store_count(const World *world) {
    return world->count;
}

void store_add(World *world, int province_id, const char *name,
               const char *owner, const char *terrain, int troops, int gold) {
    Province *province = &world->items[world->count];
    province->id = province_id;
    snprintf(province->name, sizeof(province->name), "%s", name);
    snprintf(province->owner, sizeof(province->owner), "%s", owner);
    snprintf(province->terrain, sizeof(province->terrain), "%s", terrain);
    province->troops = troops;
    province->gold = gold;
    world->count += 1;
}

int store_capacity(const char *terrain) {
    if (strcmp(terrain, "plains") == 0) {
        return 5000;
    } else if (strcmp(terrain, "hills") == 0) {
        return 4000;
    } else if (strcmp(terrain, "forest") == 0) {
        return 4500;
    }
    return 8000;
}

int store_defense(const char *terrain) {
    if (strcmp(terrain, "plains") == 0) {
        return 20;
    } else if (strcmp(terrain, "forest") == 0) {
        return 80;
    } else if (strcmp(terrain, "hills") == 0) {
        return 120;
    }
    return 200;
}

int store_attack(const char *terrain) {
    if (strcmp(terrain, "plains") == 0) {
        return 30;
    } else if (strcmp(terrain, "forest") == 0) {
        return 10;
    } else if (strcmp(terrain, "hills") == 0) {
        return 5;
    }
    return 40;
}

int store_score_bonus(const char *terrain) {
    if (strcmp(terrain, "plains") == 0) {
        return 0;
    } else if (strcmp(terrain, "forest") == 0) {
        return 25;
    } else if (strcmp(terrain, "hills") == 0) {
        return 50;
    }
    return 100;
}
