#include "common.h"

void reg_reset(Registry *registry) {
    registry->count = 0;
}

StatusCode reg_add(Registry *registry, const Player *player) {
    int index;
    int position;
    if (registry->count >= MAX_PLAYERS) return ST_FULL;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, player->id) == 0) return ST_DUP;
    }
    position = registry->count;
    while (position > 0 &&
           strcmp(registry->players[position - 1].id, player->id) > 0) {
        registry->players[position] = registry->players[position - 1];
        position -= 1;
    }
    registry->players[position] = *player;
    registry->count += 1;
    return ST_OK;
}

Player *reg_find(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, id) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->players[index].id, id) == 0) {
            int move;
            for (move = index; move + 1 < registry->count; ++move) {
                registry->players[move] = registry->players[move + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_replace(Registry *registry, const Player *players, int count) {
    if (count > MAX_PLAYERS) count = MAX_PLAYERS;
    memcpy(registry->players, players, sizeof(Player) * (size_t)count);
    registry->count = count;
}

int reg_alive_count(const Registry *registry) {
    int index;
    int total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (dom_alive(&registry->players[index])) total += 1;
    }
    return total;
}

int reg_dead_count(const Registry *registry) {
    return registry->count - reg_alive_count(registry);
}

int64_t reg_total_kills(const Registry *registry) {
    int index;
    int64_t total = 0;
    for (index = 0; index < registry->count; ++index) {
        total += registry->players[index].kills;
    }
    return total;
}
