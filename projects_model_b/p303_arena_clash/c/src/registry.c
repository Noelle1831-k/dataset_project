#include "common.h"

void reg_init(Registry *registry)
{
    registry->count = 0;
}

DomPlayer *reg_find(Registry *registry, const char *pid)
{
    size_t i;

    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->players[i].pid, pid) == 0) {
            return &registry->players[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const DomPlayer *player)
{
    if (reg_find(registry, player->pid) != NULL ||
        registry->count >= AD_MAX_PLAYERS) {
        return false;
    }
    dom_clone(&registry->players[registry->count], player);
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *pid)
{
    size_t i;
    size_t j;

    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->players[i].pid, pid) != 0) {
            continue;
        }
        for (j = i + 1; j < registry->count; j++) {
            registry->players[j - 1] = registry->players[j];
        }
        registry->count--;
        return true;
    }
    return false;
}

void reg_restore(Registry *registry, const DomPlayer *players, size_t count)
{
    size_t i;

    registry->count = count > AD_MAX_PLAYERS ? AD_MAX_PLAYERS : count;
    for (i = 0; i < registry->count; i++) {
        dom_clone(&registry->players[i], &players[i]);
    }
}

size_t reg_active_count(const Registry *registry)
{
    size_t i;
    size_t active = 0;

    for (i = 0; i < registry->count; i++) {
        if (registry->players[i].status == DOM_ACTIVE) {
            active++;
        }
    }
    return active;
}

size_t reg_down_count(const Registry *registry)
{
    return registry->count - reg_active_count(registry);
}
