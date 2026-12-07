#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_reset(Registry *reg, const char *theater, int64_t target)
{
    memset(&reg->current, 0, sizeof(reg->current));
    if (strlen(theater) >= sizeof(reg->current.theater)) {
        return ST_BAD_ARG;
    }
    snprintf(reg->current.theater, sizeof(reg->current.theater), "%s", theater);
    reg->current.target = target;
    reg->current.initialized = true;
    reg->current.mutations = 0;
    reg->current.count = 0;
    return ST_OK;
}

StatusCode reg_add(Registry *reg, const Unit *unit)
{
    if (reg->current.count >= MAX_UNITS) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, unit->id) != NULL) {
        return ST_BAD_ARG;
    }
    reg->current.units[reg->current.count] = *unit;
    reg->current.count++;
    reg->current.mutations++;
    return ST_OK;
}

Unit *reg_find(Registry *reg, const char *id)
{
    for (int i = 0; i < reg->current.count; i++) {
        if (strcmp(reg->current.units[i].id, id) == 0) {
            return &reg->current.units[i];
        }
    }
    return NULL;
}

const Unit *reg_find_const(const Registry *reg, const char *id)
{
    for (int i = 0; i < reg->current.count; i++) {
        if (strcmp(reg->current.units[i].id, id) == 0) {
            return &reg->current.units[i];
        }
    }
    return NULL;
}

bool reg_exists(const Registry *reg, const char *id)
{
    return reg_find_const(reg, id) != NULL;
}

int reg_count(const Registry *reg)
{
    return reg->current.count;
}

const Unit *reg_units(const Registry *reg)
{
    return reg->current.units;
}

void reg_snapshot(const Registry *reg, Snapshot *out)
{
    *out = reg->current;
}

void reg_restore(Registry *reg, const Snapshot *image)
{
    reg->current = *image;
}
