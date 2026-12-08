#include "common.h"

bool reg_add(Registry *registry, const Player *player) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->players[i].name, player->name) == 0) {
            return false;
        }
    }
    if (registry->count >= REG_CAP) {
        return false;
    }
    registry->players[registry->count] = *player;
    registry->count += 1;
    registry->registered_total += 1;
    return true;
}

Player *reg_get(Registry *registry, const char *name) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->players[i].name, name) == 0) {
            return &registry->players[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *name) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->players[i].name, name) == 0) {
            int tail = registry->count - i - 1;
            if (tail > 0) {
                memmove(&registry->players[i], &registry->players[i + 1],
                        (size_t)tail * sizeof(Player));
            }
            registry->count -= 1;
            registry->removed_total += 1;
            return true;
        }
    }
    return false;
}

void reg_note_update(Registry *registry) {
    registry->update_total += 1;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_all(Registry *registry, Player **out) {
    for (int i = 0; i < registry->count; ++i) {
        out[i] = &registry->players[i];
    }
    return registry->count;
}

int reg_sport(Registry *registry, const char *sport, Player **out) {
    int count = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->players[i].sport, sport) == 0) {
            out[count++] = &registry->players[i];
        }
    }
    return count;
}
