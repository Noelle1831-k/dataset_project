#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof *reg);
}

int reg_size(const Registry *reg) {
    return reg->live;
}

bool reg_is_full(const Registry *reg) {
    return reg->live >= ASTRA_CAPACITY;
}

static int reg_lower_bound(const Registry *reg, const char *oid) {
    int lo = 0;
    int hi = reg->live;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (strcmp(reg->items[mid].oid, oid) < 0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

Entity *reg_get(Registry *reg, const char *oid) {
    int index = reg_lower_bound(reg, oid);
    if (index >= reg->live) {
        return NULL;
    }
    if (strcmp(reg->items[index].oid, oid) != 0) {
        return NULL;
    }
    return &reg->items[index];
}

const Entity *reg_get_const(const Registry *reg, const char *oid) {
    int index = reg_lower_bound(reg, oid);
    if (index >= reg->live) {
        return NULL;
    }
    if (strcmp(reg->items[index].oid, oid) != 0) {
        return NULL;
    }
    return &reg->items[index];
}

StatusCode reg_insert(Registry *reg, const Entity *ent, Fault *fault) {
    int index = reg_lower_bound(reg, ent->oid);
    if (index < reg->live && strcmp(reg->items[index].oid, ent->oid) == 0) {
        fault_raise(fault, "DUP");
        return ST_BAD_ARG;
    }
    if (reg->live >= ASTRA_CAPACITY) {
        fault_raise(fault, "CAPACITY");
        return ST_BAD_ARG;
    }
    if (index < reg->live) {
        memmove(&reg->items[index + 1], &reg->items[index],
                sizeof(Entity) * (size_t)(reg->live - index));
    }
    reg->items[index] = *ent;
    reg->live += 1;
    reg->counts[(int)ent->kind] += 1;
    return ST_OK;
}

StatusCode reg_drop(Registry *reg, const char *oid, Entity *out, Fault *fault) {
    int index = reg_lower_bound(reg, oid);
    if (index >= reg->live || strcmp(reg->items[index].oid, oid) != 0) {
        fault_raise(fault, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    *out = reg->items[index];
    if (index + 1 < reg->live) {
        memmove(&reg->items[index], &reg->items[index + 1],
                sizeof(Entity) * (size_t)(reg->live - index - 1));
    }
    reg->live -= 1;
    reg->counts[(int)out->kind] -= 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Entity *ent, Fault *fault) {
    int index = reg_lower_bound(reg, ent->oid);
    if (index >= reg->live || strcmp(reg->items[index].oid, ent->oid) != 0) {
        fault_raise(fault, "NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (reg->items[index].kind != ent->kind) {
        reg->counts[(int)reg->items[index].kind] -= 1;
        reg->counts[(int)ent->kind] += 1;
    }
    reg->items[index] = *ent;
    return ST_OK;
}

int reg_count_of(const Registry *reg, KindId kind) {
    int index = (int)kind;
    if (index < 0 || index >= KIND_COUNT) {
        return 0;
    }
    return reg->counts[index];
}
