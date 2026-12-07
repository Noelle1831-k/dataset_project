#include "app.h"

typedef struct {
    const char *name;
    long long mult;
    long long cost;
    long long unlock_cost;
} WeaponDef;

static const WeaponDef WEAPON_TABLE[] = {
    {"blade", 10000, 10, 0},
    {"spear", 12500, 18, 8},
    {"axe", 15000, 25, 12},
    {"cannon", 20000, 40, 20},
};

Fighter fighter_make(const char *fid, long long hp, long long atk, long long defense) {
    Fighter fighter;
    memset(&fighter, 0, sizeof(fighter));
    snprintf(fighter.fid, sizeof(fighter.fid), "%s", fid);
    fighter.hp = hp;
    fighter.max_hp = hp;
    fighter.atk = atk;
    fighter.defense = defense;
    fighter.energy = 100;
    fighter.score = 0;
    fighter.kills = 0;
    fighter.alive = 1;
    return fighter;
}

void fighter_copy(Fighter *dst, const Fighter *src) {
    memcpy(dst, src, sizeof(Fighter));
}

void world_reset(World *world) {
    memset(world, 0, sizeof(World));
    world->points = 10;
    snprintf(world->unlocked[0], MAX_TOKEN, "%s", "blade");
    world->unlocked_count = 1;
    world->count = 0;
    world->snap_count = 0;
}

Fighter *world_find(World *world, const char *fid) {
    if (fid == NULL || fid[0] == '\0') {
        return NULL;
    }
    for (int i = 0; i < world->count; i += 1) {
        if (strcmp(world->fighters[i].fid, fid) == 0) {
            return &world->fighters[i];
        }
    }
    return NULL;
}

int world_add(World *world, const Fighter *fighter) {
    if (world->count >= MAX_FIGHTERS) {
        return 0;
    }
    fighter_copy(&world->fighters[world->count], fighter);
    world->count += 1;
    return 1;
}

int world_owns(const World *world, const char *weapon) {
    for (int i = 0; i < world->unlocked_count; i += 1) {
        if (strcmp(world->unlocked[i], weapon) == 0) {
            return 1;
        }
    }
    return 0;
}

int world_unlock(World *world, const char *weapon) {
    if (world->unlocked_count >= MAX_WEAPONS || world_owns(world, weapon)) {
        return 0;
    }
    snprintf(world->unlocked[world->unlocked_count], MAX_TOKEN, "%s", weapon);
    world->unlocked_count += 1;
    return 1;
}

int weapon_lookup(const char *name, long long *mult, long long *cost, long long *unlock_cost) {
    int size = (int)(sizeof(WEAPON_TABLE) / sizeof(WEAPON_TABLE[0]));
    for (int i = 0; i < size; i += 1) {
        if (strcmp(WEAPON_TABLE[i].name, name) == 0) {
            if (mult != NULL) {
                *mult = WEAPON_TABLE[i].mult;
            }
            if (cost != NULL) {
                *cost = WEAPON_TABLE[i].cost;
            }
            if (unlock_cost != NULL) {
                *unlock_cost = WEAPON_TABLE[i].unlock_cost;
            }
            return 1;
        }
    }
    return 0;
}
