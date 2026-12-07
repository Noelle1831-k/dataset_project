#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_add(Registry *registry, const Player *player) {
    if (registry->count >= MAX_PLAYERS || reg_find(registry, player->name) != NULL) {
        return false;
    }
    registry->players[registry->count] = *player;
    registry->count += 1;
    return true;
}

Player *reg_find(Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->players[index].name, name) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

const Player *reg_find_const(const Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->players[index].name, name) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->players[index].name, name) == 0) {
            const int tail = registry->count - index - 1;
            if (tail > 0) {
                memmove(&registry->players[index], &registry->players[index + 1],
                        (size_t)tail * sizeof(Player));
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}
