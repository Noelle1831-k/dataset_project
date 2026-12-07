#include "common.h"

void reg_init(Registry *registry)
{
    registry->budget = TEAM_BUDGET;
    registry->count = 0;
}

bool reg_has(const Registry *registry, const char *ident)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

Athlete *reg_get(Registry *registry, const char *ident)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].ident, ident) == 0) {
            return &registry->players[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Athlete *athlete)
{
    if (reg_has(registry, athlete->ident)) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_PLAYERS) {
        return ST_EMPTY;
    }
    registry->players[registry->count] = *athlete;
    registry->count++;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *ident)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->players[index].ident, ident) == 0) {
            for (int move = index + 1; move < registry->count; move++) {
                registry->players[move - 1] = registry->players[move];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

int reg_all(const Registry *registry, Athlete *out)
{
    for (int index = 0; index < registry->count; index++) {
        out[index] = registry->players[index];
    }
    return registry->count;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot)
{
    snapshot->budget = registry->budget;
    snapshot->count = registry->count;
    memcpy(snapshot->players, registry->players, sizeof(Athlete) * (size_t)registry->count);
}

void reg_restore(Registry *registry, const Snapshot *snapshot)
{
    registry->budget = snapshot->budget;
    registry->count = snapshot->count;
    memcpy(registry->players, snapshot->players, sizeof(Athlete) * (size_t)snapshot->count);
}
