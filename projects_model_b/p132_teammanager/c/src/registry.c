#include "common.h"

void reg_clear(Registry *registry) {
    registry->count = 0;
}

bool reg_add(Registry *registry, const Player *player) {
    if (registry->count >= TM_MAX_PLAYERS) {
        return false;
    }
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, player->id) == 0) {
            return false;
        }
    }
    registry->players[registry->count] = *player;
    registry->count += 1;
    return true;
}

Player *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, id) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_wage(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->players[index].wage;
    }
    return total;
}
