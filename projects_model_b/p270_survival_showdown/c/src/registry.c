#include "common.h"

void reg_clear(Registry *registry) {
    registry->count = 0;
    registry->active = 0;
}

const char *reg_add(Registry *registry, const Enemy *enemy) {
    if (registry->count >= ENEMY_CAP) {
        return "CAP";
    }
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].ident, enemy->ident) == 0) {
            return "DUP_ID";
        }
    }
    registry->items[registry->count] = *enemy;
    registry->count++;
    if (enemy->active) {
        registry->active++;
    }
    return NULL;
}

Enemy *reg_get(Registry *registry, const char *ident) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].ident, ident) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

int reg_total(const Registry *registry) {
    return registry->count;
}

int reg_active(const Registry *registry) {
    return registry->active;
}

int reg_down(const Registry *registry) {
    return registry->count - registry->active;
}

int reg_snapshot(const Registry *registry, Enemy *out) {
    for (int i = 0; i < registry->count; ++i) {
        out[i] = registry->items[i];
    }
    return registry->count;
}

void reg_restore(Registry *registry, const Enemy *enemies, int count) {
    registry->count = 0;
    registry->active = 0;
    for (int i = 0; i < count; ++i) {
        registry->items[i] = enemies[i];
        registry->count++;
        if (enemies[i].active) {
            registry->active++;
        }
    }
}
