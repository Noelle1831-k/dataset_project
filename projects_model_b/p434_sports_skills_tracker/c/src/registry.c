#include "common.h"

static bool reg_reserve(Registry *reg, size_t need) {
    if (need <= reg->cap) return true;
    size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
    while (next < need) next *= 2;
    Skill *items = (Skill *)realloc(reg->items, next * sizeof(Skill));
    if (items == NULL) return false;
    reg->items = items;
    reg->cap = next;
    return true;
}

StatusCode reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
    return ST_OK;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

int reg_find(const Registry *reg, const char *sid) {
    for (size_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].sid, sid) == 0) return (int)i;
    }
    return -1;
}

StatusCode reg_add(Registry *reg, const Skill *record) {
    if (!reg_reserve(reg, reg->count + 1)) return ST_MEMORY;
    reg->items[reg->count] = *record;
    reg->count++;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *sid) {
    int index = reg_find(reg, sid);
    if (index < 0) return ST_NOT_FOUND;
    size_t at = (size_t)index;
    if (at + 1 < reg->count) {
        memmove(&reg->items[at], &reg->items[at + 1], (reg->count - at - 1) * sizeof(Skill));
    }
    reg->count--;
    return ST_OK;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

StatusCode reg_snapshot(const Registry *reg, State *out) {
    out->items = NULL;
    out->count = 0;
    if (reg->count == 0) return ST_OK;
    Skill *items = (Skill *)malloc(reg->count * sizeof(Skill));
    if (items == NULL) return ST_MEMORY;
    memcpy(items, reg->items, reg->count * sizeof(Skill));
    out->items = items;
    out->count = reg->count;
    return ST_OK;
}

void state_free(State *state) {
    free(state->items);
    state->items = NULL;
    state->count = 0;
}

void reg_restore(Registry *reg, State *state) {
    free(reg->items);
    reg->items = state->items;
    reg->count = state->count;
    reg->cap = state->count;
    state->items = NULL;
    state->count = 0;
}
