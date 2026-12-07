#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

static int reg_find(const Registry *reg, const char *cid) {
    for (int i = 0; i < reg->n; ++i) {
        if (strcmp(reg->items[i].id, cid) == 0) return i;
    }
    return -1;
}

bool reg_has(const Registry *reg, const char *cid) {
    return reg_find(reg, cid) >= 0;
}

StatusCode reg_add(Registry *reg, const Clip *clip) {
    if (reg->n >= MAX_CLIPS) return ST_RANGE;
    reg->items[reg->n] = *clip;
    ++reg->n;
    ++reg->add_count;
    return ST_OK;
}

Clip *reg_get(Registry *reg, const char *cid) {
    const int index = reg_find(reg, cid);
    return index < 0 ? NULL : &reg->items[index];
}

StatusCode reg_replace(Registry *reg, const Clip *clip) {
    const int index = reg_find(reg, clip->id);
    if (index < 0) return ST_NOT_FOUND;
    reg->items[index] = *clip;
    ++reg->update_count;
    return ST_OK;
}

bool reg_drop(Registry *reg, const char *cid) {
    const int index = reg_find(reg, cid);
    if (index < 0) return false;
    for (int i = index; i + 1 < reg->n; ++i) {
        reg->items[i] = reg->items[i + 1];
    }
    --reg->n;
    ++reg->remove_count;
    return true;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
    out->n = reg->n;
    memcpy(out->items, reg->items, (size_t)reg->n * sizeof(Clip));
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    reg->n = snapshot->n;
    memcpy(reg->items, snapshot->items, (size_t)snapshot->n * sizeof(Clip));
}

int reg_size(const Registry *reg) {
    return reg->n;
}
