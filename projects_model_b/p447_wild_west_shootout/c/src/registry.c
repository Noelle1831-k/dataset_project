#include "common.h"

StatusCode reg_add(Registry *reg, const Combatant *entity) {
    if (reg_find(reg, entity->ident) != NULL) {
        return ST_DUP;
    }
    if (reg->count >= REG_MAX) {
        return ST_NOMEM;
    }
    dom_clone(&reg->items[reg->count], entity);
    ++reg->count;
    ++reg->turn;
    return ST_OK;
}

Combatant *reg_find(Registry *reg, const char *ident) {
    char key[20];
    dom_lower(key, sizeof(key), ident);
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].ident, key) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_require(Registry *reg, const char *ident, Combatant **out) {
    Combatant *entity = reg_find(reg, ident);
    if (entity == NULL) {
        return ST_NOT_FOUND;
    }
    *out = entity;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *ident, Combatant *out) {
    Combatant *entity = reg_find(reg, ident);
    if (entity == NULL) {
        return ST_NOT_FOUND;
    }
    dom_clone(out, entity);
    int position = (int)(entity - reg->items);
    for (int index = position; index + 1 < reg->count; ++index) {
        reg->items[index] = reg->items[index + 1];
    }
    --reg->count;
    ++reg->turn;
    return ST_OK;
}

int reg_all(Registry *reg, Combatant *out, int cap) {
    int count = reg->count < cap ? reg->count : cap;
    for (int index = 0; index < count; ++index) {
        dom_clone(&out[index], &reg->items[index]);
    }
    for (int index = 1; index < count; ++index) {
        Combatant moving = out[index];
        int scan = index - 1;
        while (scan >= 0 && strcmp(out[scan].ident, moving.ident) > 0) {
            out[scan + 1] = out[scan];
            --scan;
        }
        out[scan + 1] = moving;
    }
    return count;
}

Snapshot *reg_snapshot(const Registry *reg) {
    Snapshot *image = malloc(sizeof(Snapshot));
    if (image == NULL) {
        return NULL;
    }
    image->turn = reg->turn;
    image->count = reg->count;
    image->clones = NULL;
    if (reg->count > 0) {
        image->clones = malloc(sizeof(Combatant) * (size_t)reg->count);
        if (image->clones == NULL) {
            free(image);
            return NULL;
        }
        for (int index = 0; index < reg->count; ++index) {
            dom_clone(&image->clones[index], &reg->items[index]);
        }
    }
    return image;
}

void reg_restore(Registry *reg, const Snapshot *image) {
    reg->turn = image->turn;
    reg->count = image->count;
    for (int index = 0; index < image->count; ++index) {
        dom_clone(&reg->items[index], &image->clones[index]);
    }
}

Counters reg_aggregate(const Registry *reg) {
    Counters counters = {0, 0, 0, 0, 0};
    for (int index = 0; index < reg->count; ++index) {
        const Combatant *entity = &reg->items[index];
        ++counters.entities;
        if (strcmp(entity->status, "up") == 0) {
            ++counters.up;
        } else {
            ++counters.down;
        }
        counters.kills += entity->kills;
        counters.bounty += entity->bounty;
    }
    return counters;
}
