#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_has(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

Player *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].id, id) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Player *player) {
    if (registry->count >= REG_MAX) {
        return false;
    }
    registry->players[registry->count] = *player;
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].id, id) == 0) {
            for (int slot = index + 1; slot < registry->count; slot++) {
                registry->players[slot - 1] = registry->players[slot];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}
