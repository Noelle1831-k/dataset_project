#include "common.h"

static int compare_presets(const void *left, const void *right)
{
    const Preset *a = *(const Preset *const *)left;
    const Preset *b = *(const Preset *const *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(Registry));
    for (int index = 0; index < 3; index++) {
        reg->effect_counts[index] = 0;
    }
}

StatusCode reg_add(Registry *reg, const Preset *preset)
{
    if (reg_has(reg, preset->id)) {
        return ST_BAD_ARG;
    }
    if (reg->count >= MAX_PRESETS) {
        return ST_BAD_ARG;
    }
    Preset copy = *preset;
    reg->seq += 1;
    copy.seq = reg->seq;
    reg->items[reg->count] = copy;
    reg->count += 1;
    int effect = dom_effect_index(copy.effect);
    if (effect >= 0) {
        reg->effect_counts[effect] += 1;
    }
    return ST_OK;
}

Preset *reg_find(Registry *reg, const char *id)
{
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *id)
{
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_remove(Registry *reg, const char *id)
{
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            int effect = dom_effect_index(reg->items[index].effect);
            if (effect >= 0 && reg->effect_counts[effect] > 0) {
                reg->effect_counts[effect] -= 1;
            }
            for (int move = index; move + 1 < reg->count; move++) {
                reg->items[move] = reg->items[move + 1];
            }
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_retag(Registry *reg, const char *new_effect, const char *old_effect)
{
    int fresh = dom_effect_index(new_effect);
    int stale = dom_effect_index(old_effect);
    if (fresh >= 0) {
        reg->effect_counts[fresh] += 1;
    }
    if (stale >= 0 && reg->effect_counts[stale] > 0) {
        reg->effect_counts[stale] -= 1;
    }
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

bool reg_is_empty(const Registry *reg)
{
    return reg->count == 0;
}

int reg_sorted(const Registry *reg, Preset **out)
{
    for (int index = 0; index < reg->count; index++) {
        out[index] = (Preset *)&reg->items[index];
    }
    qsort(out, (size_t)reg->count, sizeof(Preset *), compare_presets);
    return reg->count;
}

void reg_snapshot(const Registry *reg, Snapshot *snap)
{
    snap->items = (Preset *)malloc(sizeof(Preset) * (size_t)(reg->count > 0 ? reg->count : 1));
    if (snap->items == NULL) {
        snap->count = 0;
        snap->seq = reg->seq;
        return;
    }
    memcpy(snap->items, reg->items, sizeof(Preset) * (size_t)reg->count);
    snap->count = reg->count;
    snap->seq = reg->seq;
}

void reg_restore(Registry *reg, const Snapshot *snap)
{
    memcpy(reg->items, snap->items, sizeof(Preset) * (size_t)snap->count);
    reg->count = snap->count;
    reg->seq = snap->seq;
    for (int index = 0; index < 3; index++) {
        reg->effect_counts[index] = 0;
    }
    for (int index = 0; index < snap->count; index++) {
        int effect = dom_effect_index(snap->items[index].effect);
        if (effect >= 0) {
            reg->effect_counts[effect] += 1;
        }
    }
}
