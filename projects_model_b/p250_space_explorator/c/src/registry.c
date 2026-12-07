#include "common.h"

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
    for (int i = 0; i < KIND_COUNT; ++i) {
        reg->counts[i] = 0;
    }
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

static bool reg_reserve(Registry *reg, int need) {
    if (need <= reg->cap) {
        return true;
    }
    int next = reg->cap == 0 ? 16 : reg->cap * 2;
    while (next < need) {
        next = next * 2;
    }
    Body *grown = (Body *)realloc(reg->items, (size_t)next * sizeof(Body));
    if (grown == NULL) {
        return false;
    }
    reg->items = grown;
    reg->cap = next;
    return true;
}

int reg_kind_index(const char *kind) {
    for (int i = 0; i < KIND_COUNT; ++i) {
        if (strcmp(kind, KIND_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const Body *reg_find(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Body *body) {
    int slot = 0;
    if (reg_find(reg, body->id) != NULL) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    reg->items[reg->count] = *body;
    reg->count += 1;
    slot = reg_kind_index(body->kind);
    if (slot >= 0) {
        reg->counts[slot] += 1;
    }
    return true;
}

void reg_replace(Registry *reg, const Body *body) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, body->id) == 0) {
            int old_slot = reg_kind_index(reg->items[i].kind);
            int new_slot = reg_kind_index(body->kind);
            if (old_slot >= 0) {
                reg->counts[old_slot] -= 1;
            }
            if (new_slot >= 0) {
                reg->counts[new_slot] += 1;
            }
            reg->items[i] = *body;
            return;
        }
    }
    if (reg_reserve(reg, reg->count + 1)) {
        reg->items[reg->count] = *body;
        reg->count += 1;
        int slot = reg_kind_index(body->kind);
        if (slot >= 0) {
            reg->counts[slot] += 1;
        }
    }
}

bool reg_remove(Registry *reg, const char *id, Body *out) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            int slot = reg_kind_index(reg->items[i].kind);
            *out = reg->items[i];
            for (int j = i; j + 1 < reg->count; ++j) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count -= 1;
            if (slot >= 0) {
                reg->counts[slot] -= 1;
            }
            return true;
        }
    }
    return false;
}

int64_t reg_kind_count(const Registry *reg, int index) {
    if (index < 0 || index >= KIND_COUNT) {
        return 0;
    }
    return reg->counts[index];
}
