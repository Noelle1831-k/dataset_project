#include "common.h"

static int reg_cmp_sid(const void *lhs, const void *rhs)
{
    const Segment *left = (const Segment *)lhs;
    const Segment *right = (const Segment *)rhs;
    return strcmp(left->sid, right->sid);
}

void reg_init(Registry *reg)
{
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
    reg->rev = 0;
}

void reg_free(Registry *reg)
{
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

Segment *reg_find(Registry *reg, const char *sid)
{
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

static StatusCode reg_reserve(Registry *reg, int needed)
{
    int cap;
    Segment *grown;
    if (needed <= reg->cap) {
        return ST_OK;
    }
    cap = reg->cap == 0 ? 8 : reg->cap;
    while (cap < needed) {
        cap *= 2;
    }
    grown = (Segment *)realloc(reg->items, (size_t)cap * sizeof(Segment));
    if (grown == NULL) {
        return ST_EMPTY;
    }
    reg->items = grown;
    reg->cap = cap;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const Segment *seg)
{
    Segment *slot = reg_find(reg, seg->sid);
    StatusCode status;
    if (slot != NULL) {
        memcpy(slot, seg, sizeof(Segment));
        return ST_OK;
    }
    status = reg_reserve(reg, reg->count + 1);
    if (status != ST_OK) {
        return status;
    }
    memcpy(&reg->items[reg->count], seg, sizeof(Segment));
    reg->count += 1;
    return ST_OK;
}

bool reg_drop(Registry *reg, const char *sid)
{
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].sid, sid) == 0) {
            int j;
            for (j = i; j + 1 < reg->count; j++) {
                memcpy(&reg->items[j], &reg->items[j + 1], sizeof(Segment));
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

int reg_ordered(const Registry *reg, Segment *out, int cap)
{
    int i;
    int kept = reg->count < cap ? reg->count : cap;
    for (i = 0; i < kept; i++) {
        memcpy(&out[i], &reg->items[i], sizeof(Segment));
    }
    qsort(out, (size_t)kept, sizeof(Segment), reg_cmp_sid);
    return kept;
}

int64_t reg_bump(Registry *reg)
{
    reg->rev += 1;
    return reg->rev;
}

StatusCode reg_snapshot(const Registry *reg, Snapshot *out)
{
    int i;
    out->segs = NULL;
    out->count = reg->count;
    out->rev = reg->rev;
    if (reg->count == 0) {
        return ST_OK;
    }
    out->segs = (Segment *)malloc((size_t)reg->count * sizeof(Segment));
    if (out->segs == NULL) {
        out->count = 0;
        return ST_EMPTY;
    }
    for (i = 0; i < reg->count; i++) {
        memcpy(&out->segs[i], &reg->items[i], sizeof(Segment));
    }
    return ST_OK;
}

void reg_restore(Registry *reg, const Snapshot *snap)
{
    int i;
    reg_free(reg);
    reg->rev = snap->rev;
    if (snap->count == 0) {
        return;
    }
    if (reg_reserve(reg, snap->count) != ST_OK) {
        return;
    }
    for (i = 0; i < snap->count; i++) {
        memcpy(&reg->items[i], &snap->segs[i], sizeof(Segment));
    }
    reg->count = snap->count;
}

void snap_free(Snapshot *snap)
{
    free(snap->segs);
    snap->segs = NULL;
    snap->count = 0;
}
