#include "common.h"

static int reg_find(const Registry *reg, const char *id)
{
    int index = 0;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->drivers[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

DriftDriver *reg_get(Registry *reg, const char *id)
{
    int index = reg_find(reg, id);
    if (index < 0) {
        return NULL;
    }
    return &reg->drivers[index];
}

StatusCode reg_add(Registry *reg, const DriftDriver *driver)
{
    if (reg_find(reg, driver->id) >= 0) {
        return ST_DUP;
    }
    if (reg->count >= MAX_DRIVERS) {
        return ST_LIMIT;
    }
    reg->drivers[reg->count] = *driver;
    reg->count++;
    return ST_OK;
}

int64_t reg_total_runs(const Registry *reg)
{
    int index = 0;
    int64_t total = 0;
    for (index = 0; index < reg->count; index++) {
        total += reg->drivers[index].runs;
    }
    return total;
}

void reg_snapshot(const Registry *reg, Snapshot *snap)
{
    snap->count = reg->count;
    if (reg->count > 0) {
        memcpy(snap->drivers, reg->drivers, sizeof(DriftDriver) * (size_t)reg->count);
    }
    snap->session = reg->session;
}

void reg_restore(Registry *reg, const Snapshot *snap)
{
    reg->count = snap->count;
    if (snap->count > 0) {
        memcpy(reg->drivers, snap->drivers, sizeof(DriftDriver) * (size_t)snap->count);
    }
    reg->session = snap->session;
}
