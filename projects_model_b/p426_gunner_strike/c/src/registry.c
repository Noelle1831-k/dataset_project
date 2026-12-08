#include "common.h"

void reg_replace(Registry *registry, const Enemy *enemies, int count) {
    int index = 0;
    if (count > MAX_ENEMIES) {
        count = MAX_ENEMIES;
    }
    memset(registry, 0, sizeof(*registry));
    for (index = 0; index < 100; index++) {
        registry->positions[index] = -1;
    }
    for (index = 0; index < count; index++) {
        registry->items[index] = enemies[index];
        if (enemies[index].eid >= 0 && enemies[index].eid < 100) {
            registry->positions[enemies[index].eid] = index;
        }
    }
    registry->count = count;
}

Enemy *reg_get(Registry *registry, i64 eid) {
    int position = 0;
    if (eid < 0 || eid >= 100) {
        return NULL;
    }
    position = registry->positions[eid];
    if (position < 0 || position >= registry->count) {
        return NULL;
    }
    return &registry->items[position];
}

int reg_alive(Registry *registry, Enemy **out, int capacity) {
    int index = 0;
    int found = 0;
    for (index = 0; index < registry->count && found < capacity; index++) {
        if (strcmp(registry->items[index].status, "alive") == 0) {
            out[found++] = &registry->items[index];
        }
    }
    return found;
}

int reg_dead(Registry *registry, Enemy **out, int capacity) {
    int index = 0;
    int found = 0;
    for (index = 0; index < registry->count && found < capacity; index++) {
        if (strcmp(registry->items[index].status, "dead") == 0) {
            out[found++] = &registry->items[index];
        }
    }
    return found;
}

int reg_count_status(const Registry *registry, const char *status) {
    int index = 0;
    int total = 0;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].status, status) == 0) {
            total++;
        }
    }
    return total;
}

i64 reg_hp_total(const Registry *registry) {
    int index = 0;
    i64 total = 0;
    for (index = 0; index < registry->count; index++) {
        total += registry->items[index].hp;
    }
    return total;
}
