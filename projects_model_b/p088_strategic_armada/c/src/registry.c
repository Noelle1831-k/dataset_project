#include "common.h"

static int compare_ship_ident(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_add(Registry *reg, const Ship *ship) {
    for (int i = 0; i < reg->count; ++i) if (strcmp(reg->ships[i].ident, ship->ident) == 0) return ST_DUPLICATE;
    if (reg->count >= MAX_SHIPS) return ST_LIMIT;
    reg->ships[reg->count++] = *ship;
    return ST_OK;
}

StatusCode reg_lookup(Registry *reg, const char *ident, Ship **out) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->ships[i].ident, ident) == 0) { *out = &reg->ships[i]; return ST_OK; }
    }
    return ST_NOT_FOUND;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_sorted(const Registry *reg, Ship *out) {
    for (int i = 0; i < reg->count; ++i) out[i] = reg->ships[i];
    qsort(out, (size_t)reg->count, sizeof(Ship), compare_ship_ident);
}

void reg_counts(const Registry *reg, int64_t *ready, int64_t *deployed, int64_t *destroyed, int64_t *damaged) {
    *ready = 0; *deployed = 0; *destroyed = 0; *damaged = 0;
    for (int i = 0; i < reg->count; ++i) {
        const Ship *ship = &reg->ships[i];
        if (ship->status == SHIP_READY) (*ready)++;
        else if (ship->status == SHIP_DEPLOYED) (*deployed)++;
        else (*destroyed)++;
        if (ship->status != SHIP_DESTROYED && ship->hull < ship->max_hull) (*damaged)++;
    }
}

void reg_export(const Registry *reg, Ship *out) {
    reg_sorted(reg, out);
}

void reg_import(Registry *reg, const Ship *rows, int count) {
    reg->count = count;
    for (int i = 0; i < count; ++i) reg->ships[i] = rows[i];
}
