#include "common.h"

void reg_clear(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_reset(Registry *registry, int64_t budget) {
    reg_clear(registry);
    registry->initialized = true;
    registry->budget = budget;
}

void reg_add_sniper(Registry *registry, const Sniper *sniper) {
    if (registry->sniper_count >= MAX_ENTITIES) return;
    registry->snipers[registry->sniper_count] = *sniper;
    registry->sniper_count++;
}

void reg_add_mission(Registry *registry, const Mission *mission) {
    if (registry->mission_count >= MAX_ENTITIES) return;
    registry->missions[registry->mission_count] = *mission;
    registry->mission_count++;
}

Sniper *reg_find_sniper(Registry *registry, const char *id) {
    for (int index = 0; index < registry->sniper_count; ++index) {
        if (strcmp(registry->snipers[index].id, id) == 0) {
            return &registry->snipers[index];
        }
    }
    return NULL;
}

Mission *reg_find_mission(Registry *registry, const char *id) {
    for (int index = 0; index < registry->mission_count; ++index) {
        if (strcmp(registry->missions[index].id, id) == 0) {
            return &registry->missions[index];
        }
    }
    return NULL;
}

int reg_sniper_count(const Registry *registry) {
    return registry->sniper_count;
}

int reg_mission_count(const Registry *registry) {
    return registry->mission_count;
}

void reg_tally(const Registry *registry, int *cleared, int *failed) {
    *cleared = 0;
    *failed = 0;
    for (int index = 0; index < registry->mission_count; ++index) {
        if (registry->missions[index].status == MISSION_CLEARED) (*cleared)++;
        if (registry->missions[index].status == MISSION_FAILED) (*failed)++;
    }
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}
