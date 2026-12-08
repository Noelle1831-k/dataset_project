#include "common.h"

void reg_init(Registry *registry, int64_t base_hp, int max_ticks) {
    memset(registry, 0, sizeof(Registry));
    registry->inited = base_hp > 0;
    registry->base_hp = base_hp;
    registry->max_ticks = max_ticks;
    registry->ticks = 0;
    registry->sniper_count = 0;
    registry->enemy_count = 0;
    registry->eliminated = 0;
    registry->breached = 0;
}

bool reg_has_id(const Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->sniper_count; index++) {
        if (strcmp(registry->snipers[index].ident, ident) == 0) {
            return true;
        }
    }
    for (index = 0; index < registry->enemy_count; index++) {
        if (strcmp(registry->enemies[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add_sniper(Registry *registry, const Sniper *sniper) {
    if (registry->sniper_count >= MAX_SNIPERS) {
        return false;
    }
    registry->snipers[registry->sniper_count] = *sniper;
    registry->sniper_count++;
    return true;
}

bool reg_add_enemy(Registry *registry, const Enemy *enemy) {
    if (registry->enemy_count >= MAX_ENEMIES) {
        return false;
    }
    registry->enemies[registry->enemy_count] = *enemy;
    registry->enemy_count++;
    return true;
}

Sniper *reg_find_sniper(Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->sniper_count; index++) {
        if (strcmp(registry->snipers[index].ident, ident) == 0) {
            return &registry->snipers[index];
        }
    }
    return NULL;
}

Enemy *reg_find_enemy(Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->enemy_count; index++) {
        if (strcmp(registry->enemies[index].ident, ident) == 0) {
            return &registry->enemies[index];
        }
    }
    return NULL;
}

int reg_active_count(const Registry *registry) {
    int index;
    int count = 0;
    for (index = 0; index < registry->enemy_count; index++) {
        if (registry->enemies[index].active) {
            count++;
        }
    }
    return count;
}
