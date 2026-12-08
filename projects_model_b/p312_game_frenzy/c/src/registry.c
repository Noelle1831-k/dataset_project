#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_add(Registry *registry, const Player *player) {
    if (reg_find(registry, player->pid) != NULL) {
        return -1;
    }
    if (registry->count >= MAX_PLAYERS) {
        return -1;
    }
    registry->players[registry->count] = *player;
    ++registry->count;
    return 0;
}

Player *reg_find(Registry *registry, const char *pid) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].pid, pid) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

const Player *reg_find_const(const Registry *registry, const char *pid) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].pid, pid) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_alive_count(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (dom_alive(&registry->players[index])) {
            ++total;
        }
    }
    return total;
}

int64_t reg_total_kos(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->players[index].kos;
    }
    return total;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->tick = registry->tick;
    snapshot->count = registry->count;
    memcpy(snapshot->players, registry->players,
           sizeof(Player) * (size_t)registry->count);
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->tick = snapshot->tick;
    registry->count = snapshot->count;
    memcpy(registry->players, snapshot->players,
           sizeof(Player) * (size_t)snapshot->count);
}

int64_t reg_tick(const Registry *registry) {
    return registry->tick;
}

void reg_advance(Registry *registry, int64_t amount) {
    registry->tick += amount;
}
