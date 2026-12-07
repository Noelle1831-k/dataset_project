#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_contains_id(const Registry *registry, int64_t id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (registry->players[index].id == id) {
            return true;
        }
    }
    return false;
}

bool reg_contains_name(const Registry *registry, const char *name) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].name, name) == 0) {
            return true;
        }
    }
    return false;
}

Player *reg_get(Registry *registry, int64_t id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (registry->players[index].id == id) {
            return &registry->players[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Player *player) {
    if (registry->count >= ARENA_MAX_PLAYERS) {
        return false;
    }
    registry->players[registry->count] = *player;
    registry->count += 1;
    return true;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_alive_count(const Registry *registry) {
    int index;
    int total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].status, "alive") == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_down_count(const Registry *registry) {
    int index;
    int total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].status, "down") == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_team_count(const Registry *registry, const char *team) {
    int index;
    int total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].team, team) == 0) {
            total += 1;
        }
    }
    return total;
}

int64_t reg_total_score(const Registry *registry) {
    int index;
    int64_t total = 0;
    for (index = 0; index < registry->count; ++index) {
        total += registry->players[index].score;
    }
    return total;
}

void reg_snapshot(const Registry *registry, Player out[ARENA_MAX_PLAYERS], int *count) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        out[index] = registry->players[index];
    }
    *count = registry->count;
}

void reg_restore(Registry *registry, const Player *roster, int count) {
    int index;
    registry->count = count;
    for (index = 0; index < count; ++index) {
        registry->players[index] = roster[index];
    }
}
