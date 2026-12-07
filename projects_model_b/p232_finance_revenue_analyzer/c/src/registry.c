#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_add(Registry *reg, const Source *source)
{
    if (reg->count >= MAX_SOURCES || reg_find(reg, source->id) >= 0) {
        return ST_DUPLICATE;
    }
    dom_clone(&reg->items[reg->count], source);
    ++reg->count;
    return ST_OK;
}

int reg_find(const Registry *reg, const char *id)
{
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int reg_remove(Registry *reg, const char *id)
{
    int index = reg_find(reg, id);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < reg->count; ++i) {
        reg->items[i] = reg->items[i + 1];
    }
    --reg->count;
    memset(&reg->items[reg->count], 0, sizeof(Source));
    return 1;
}

void reg_snapshot(const Registry *reg, Snapshot *out)
{
    out->count = reg->count;
    if (reg->count > 0) {
        memcpy(out->items, reg->items, sizeof(Source) * (size_t)reg->count);
    }
}

void reg_restore(Registry *reg, const Snapshot *snapshot)
{
    reg->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(reg->items, snapshot->items, sizeof(Source) * (size_t)snapshot->count);
    }
}
