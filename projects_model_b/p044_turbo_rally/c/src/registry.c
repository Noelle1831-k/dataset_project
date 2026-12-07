#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

static int reg_reserve_vehicles(Registry *reg, int needed)
{
    if (needed <= reg->cap) {
        return 1;
    }
    int cap = reg->cap == 0 ? 16 : reg->cap * 2;
    while (cap < needed) {
        cap *= 2;
    }
    Vehicle *grown = realloc(reg->vehicles, (size_t)cap * sizeof(Vehicle));
    if (grown == NULL) {
        return 0;
    }
    reg->vehicles = grown;
    reg->cap = cap;
    return 1;
}

static int reg_reserve_results(Registry *reg, int needed)
{
    if (needed <= reg->rcap) {
        return 1;
    }
    int cap = reg->rcap == 0 ? 32 : reg->rcap * 2;
    while (cap < needed) {
        cap *= 2;
    }
    Attempt *grown = realloc(reg->results, (size_t)cap * sizeof(Attempt));
    if (grown == NULL) {
        return 0;
    }
    reg->results = grown;
    reg->rcap = cap;
    return 1;
}

StatusCode reg_add(Registry *reg, const Vehicle *car)
{
    if (!reg_reserve_vehicles(reg, reg->count + 1)) {
        return ST_INTERNAL;
    }
    reg->vehicles[reg->count] = *car;
    reg->count += 1;
    return ST_OK;
}

Vehicle *reg_find(Registry *reg, const char *id)
{
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->vehicles[i].id, id) == 0) {
            return &reg->vehicles[i];
        }
    }
    return NULL;
}

StatusCode reg_append(Registry *reg, const Attempt *row)
{
    if (!reg_reserve_results(reg, reg->rcount + 1)) {
        return ST_INTERNAL;
    }
    reg->results[reg->rcount] = *row;
    reg->results[reg->rcount].sequence = reg->rcount;
    reg->rcount += 1;
    return ST_OK;
}

int reg_attempts_for(const Registry *reg, const char *id)
{
    int total = 0;
    for (int i = 0; i < reg->rcount; ++i) {
        if (strcmp(reg->results[i].id, id) == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_status_for(const Registry *reg, const char *id, const char *status)
{
    int total = 0;
    for (int i = 0; i < reg->rcount; ++i) {
        if (strcmp(reg->results[i].id, id) == 0
            && strcmp(reg->results[i].status, status) == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_class_for(const Registry *reg, const char *klass)
{
    int total = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->vehicles[i].klass, klass) == 0) {
            total += 1;
        }
    }
    return total;
}

StatusCode reg_snapshot(const Registry *reg, Snapshot *out)
{
    Snapshot snap;
    memset(&snap, 0, sizeof(snap));
    if (reg->count > 0) {
        snap.vehicles = malloc((size_t)reg->count * sizeof(Vehicle));
        if (snap.vehicles == NULL) {
            return ST_INTERNAL;
        }
        memcpy(snap.vehicles, reg->vehicles, (size_t)reg->count * sizeof(Vehicle));
        snap.vcount = reg->count;
    }
    if (reg->rcount > 0) {
        snap.results = malloc((size_t)reg->rcount * sizeof(Attempt));
        if (snap.results == NULL) {
            free(snap.vehicles);
            return ST_INTERNAL;
        }
        memcpy(snap.results, reg->results, (size_t)reg->rcount * sizeof(Attempt));
        snap.rcount = reg->rcount;
    }
    *out = snap;
    return ST_OK;
}

StatusCode reg_restore(Registry *reg, const Snapshot *snap)
{
    if (!reg_reserve_vehicles(reg, snap->vcount)
        || !reg_reserve_results(reg, snap->rcount)) {
        return ST_INTERNAL;
    }
    if (snap->vcount > 0) {
        memcpy(reg->vehicles, snap->vehicles, (size_t)snap->vcount * sizeof(Vehicle));
    }
    if (snap->rcount > 0) {
        memcpy(reg->results, snap->results, (size_t)snap->rcount * sizeof(Attempt));
    }
    reg->count = snap->vcount;
    reg->rcount = snap->rcount;
    return ST_OK;
}

void reg_free(Registry *reg)
{
    free(reg->vehicles);
    free(reg->results);
    memset(reg, 0, sizeof(*reg));
}

void snap_free(Snapshot *snap)
{
    free(snap->vehicles);
    free(snap->results);
    memset(snap, 0, sizeof(*snap));
}
