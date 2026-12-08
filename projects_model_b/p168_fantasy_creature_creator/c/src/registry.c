#include "common.h"

static void copy_text(char *dst, const char *src) {
    snprintf(dst, NAME_LEN, "%s", src);
}

void reg_init(Registry *reg, int capacity) {
    reg->count = 0;
    reg->capacity = capacity > MAX_ITEMS ? MAX_ITEMS : capacity;
}

bool reg_has(const Registry *reg, const char *cid) {
    int index = 0;
    while (index < reg->count) {
        if (strcmp(reg->items[index].cid, cid) == 0) {
            return true;
        }
        index += 1;
    }
    return false;
}

Creature *reg_find(Registry *reg, const char *cid) {
    int index = 0;
    while (index < reg->count) {
        if (strcmp(reg->items[index].cid, cid) == 0) {
            return &reg->items[index];
        }
        index += 1;
    }
    return NULL;
}

bool reg_full(const Registry *reg) {
    return reg->count >= reg->capacity;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

void reg_add(Registry *reg, const Creature *creature) {
    if (reg->count >= reg->capacity) {
        return;
    }
    dom_clone(&reg->items[reg->count], creature);
    copy_text(reg->order[reg->count], creature->cid);
    reg->count += 1;
}

bool reg_remove(Registry *reg, const char *cid) {
    int index = 0;
    while (index < reg->count && strcmp(reg->items[index].cid, cid) != 0) {
        index += 1;
    }
    if (index >= reg->count) {
        return false;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->items[index], &reg->items[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(Creature));
        memmove(reg->order[index], reg->order[index + 1],
                (size_t)(reg->count - index - 1) * NAME_LEN);
    }
    reg->count -= 1;
    return true;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
    out->count = reg->count;
    if (reg->count > 0) {
        memcpy(out->items, reg->items, (size_t)reg->count * sizeof(Creature));
        memcpy(out->order, reg->order, (size_t)reg->count * NAME_LEN);
    }
}

void reg_restore(Registry *reg, const Snapshot *state) {
    reg->count = state->count <= reg->capacity ? state->count : reg->capacity;
    if (reg->count > 0) {
        memcpy(reg->items, state->items, (size_t)reg->count * sizeof(Creature));
        memcpy(reg->order, state->order, (size_t)reg->count * NAME_LEN);
    }
}
