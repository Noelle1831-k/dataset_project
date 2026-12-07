#include "common.h"

void reg_clear(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

Player *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Player *reg_find_const(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Player *player) {
    if (registry->count >= TR_MAX_PLAYERS || reg_find(registry, player->id) != NULL) {
        return false;
    }
    registry->items[registry->count] = *player;
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *id, Player *removed) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            if (removed != NULL) {
                *removed = registry->items[i];
            }
            for (int j = i + 1; j < registry->count; j++) {
                registry->items[j - 1] = registry->items[j];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

int reg_snapshot(const Registry *registry, Player *out, int cap) {
    int count = registry->count < cap ? registry->count : cap;
    for (int i = 0; i < count; i++) {
        out[i] = registry->items[i];
    }
    return count;
}

void reg_restore(Registry *registry, const Player *players, int count) {
    reg_clear(registry);
    for (int i = 0; i < count && i < TR_MAX_PLAYERS; i++) {
        registry->items[i] = players[i];
        registry->count++;
    }
}

int64_t reg_total_skill(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; i++) {
        total += registry->items[i].skill;
    }
    return total;
}
