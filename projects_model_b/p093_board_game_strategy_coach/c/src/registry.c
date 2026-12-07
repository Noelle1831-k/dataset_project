#include "common.h"

void reg_clear(Registry *registry) {
    registry->count = 0;
    memset(registry->items, 0, sizeof(registry->items));
}

const Player *reg_get(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

bool reg_add(Registry *registry, const Player *player) {
    if (reg_get(registry, player->id) != NULL) return false;
    if (registry->count >= MAX_PLAYERS) return false;
    registry->items[registry->count] = *player;
    registry->count++;
    return true;
}

void reg_put(Registry *registry, const Player *player) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, player->id) == 0) {
            registry->items[index] = *player;
            return;
        }
    }
    if (registry->count < MAX_PLAYERS) {
        registry->items[registry->count] = *player;
        registry->count++;
    }
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) != 0) continue;
        for (int cursor = index; cursor + 1 < registry->count; cursor++) {
            registry->items[cursor] = registry->items[cursor + 1];
        }
        registry->count--;
        return true;
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_resources(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        total += registry->items[index].res;
    }
    return total;
}
