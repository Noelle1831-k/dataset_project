#include "app.h"

void store_init(World *world) {
    world->initialized = false;
    world->gold = 0;
    world->supply = 0;
    world->turn = 0;
    world->turn_limit = 1;
    world->reserve = 0;
    world->hist_count = 0;
}

void store_reset(World *world, int gold, int supply, int turn_limit) {
    static const int base_enemy[SECTOR_COUNT] = {40, 60, 80, 100, 120};
    world->initialized = true;
    world->gold = gold;
    world->supply = supply;
    world->turn = 0;
    world->turn_limit = turn_limit;
    world->reserve = 0;
    world->hist_count = 0;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        world->sectors[i].id = i + 1;
        world->sectors[i].enemy = base_enemy[i];
        world->sectors[i].own = 0;
    }
}

Sector *sector_at(World *world, int sid) {
    if (sid < 1 || sid > SECTOR_COUNT) {
        return NULL;
    }
    return &world->sectors[sid - 1];
}

int total_own(const World *world) {
    int total = 0;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        total += world->sectors[i].own;
    }
    return total;
}

int total_enemy(const World *world) {
    int total = 0;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        total += world->sectors[i].enemy;
    }
    return total;
}

int controlled_count(const World *world) {
    int count = 0;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        if (world->sectors[i].own > 0 && world->sectors[i].enemy == 0) {
            count += 1;
        }
    }
    return count;
}

const char *status_of(const Sector *sec) {
    if (sec->own > 0 && sec->enemy == 0) {
        return "HELD";
    }
    if (sec->own > 0) {
        return "CONTESTED";
    }
    if (sec->enemy > 0) {
        return "ENEMY";
    }
    return "EMPTY";
}

int power_of(const Sector *sec) {
    return sec->own * 2 - sec->enemy;
}

int threat_of(const Sector *sec) {
    return sec->enemy - sec->own * 2;
}
