#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

StatusCode reg_ensure_new(const Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) return ST_DUP_ID;
    }
    if (reg->count >= MAX_BODIES) return ST_CAPACITY;
    return ST_OK;
}

StatusCode reg_add(Registry *reg, const Body *body) {
    StatusCode status = reg_ensure_new(reg, body->ident);
    if (status != ST_OK) return status;
    reg->items[reg->count++] = *body;
    return ST_OK;
}

const Body *reg_find(const Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) == 0) return &reg->items[i];
    }
    return NULL;
}

StatusCode reg_replace(Registry *reg, const Body *body) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, body->ident) == 0) {
            reg->items[i] = *body;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *reg, const char *ident, Body *removed) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].ident, ident) != 0) continue;
        *removed = reg->items[i];
        for (int j = i; j + 1 < reg->count; j++) reg->items[j] = reg->items[j + 1];
        reg->count--;
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_snapshot(const Registry *reg, Body *out) {
    for (int i = 0; i < reg->count; i++) out[i] = reg->items[i];
}

void reg_restore(Registry *reg, const Body *bodies, int count) {
    for (int i = 0; i < count; i++) reg->items[i] = bodies[i];
    reg->count = count;
}

void reg_aggregate(const Registry *reg, Totals *out) {
    out->mass = 0;
    out->momentum = 0;
    out->energy = 0;
    for (int i = 0; i < reg->count; i++) {
        const Body *body = &reg->items[i];
        i64 value = 0;
        dom_energy(body, &value);
        out->mass += body->mass;
        out->momentum += body->mass * body->v;
        out->energy += value;
    }
}
