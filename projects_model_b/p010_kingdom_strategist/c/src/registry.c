#include "common.h"

RegContext *reg_create(void) {
    return (RegContext *)lex_calloc(1, sizeof(RegContext));
}

void reg_destroy(RegContext *reg) {
    if (reg == NULL) {
        return;
    }
    for (size_t index = 0; index < reg->count; ++index) {
        dom_kingdom_destroy(&reg->items[index]);
    }
    free(reg->items);
    free(reg);
}

bool reg_add(RegContext *reg, const DomKingdom *kingdom) {
    if (reg->count == reg->capacity) {
        const size_t next = reg->capacity == 0 ? 4 : reg->capacity * 2;
        DomKingdom *items =
            (DomKingdom *)lex_realloc(reg->items, next * sizeof(DomKingdom));
        if (items == NULL) {
            return false;
        }
        reg->items = items;
        reg->capacity = next;
    }
    if (!dom_kingdom_clone(&reg->items[reg->count], kingdom)) {
        return false;
    }
    reg->count += 1;
    reg->created += 1;
    return true;
}

DomKingdom *reg_get(RegContext *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_has(RegContext *reg, const char *id) {
    return reg_get(reg, id) != NULL;
}

size_t reg_count(const RegContext *reg) {
    return reg->count;
}

DomState *reg_snapshot(RegContext *reg) {
    DomState *state = dom_state_create();
    if (state == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < reg->count; ++index) {
        if (!dom_state_append_clone(state, &reg->items[index])) {
            dom_state_destroy(state);
            return NULL;
        }
    }
    return state;
}

void reg_restore(RegContext *reg, const DomState *state) {
    for (size_t index = 0; index < reg->count; ++index) {
        dom_kingdom_destroy(&reg->items[index]);
    }
    reg->count = 0;
    for (size_t index = 0; index < state->count; ++index) {
        if (reg->count == reg->capacity) {
            const size_t next = reg->capacity == 0 ? 4 : reg->capacity * 2;
            DomKingdom *items =
                (DomKingdom *)lex_realloc(reg->items, next * sizeof(DomKingdom));
            if (items == NULL) {
                break;
            }
            reg->items = items;
            reg->capacity = next;
        }
        if (!dom_kingdom_clone(&reg->items[reg->count], &state->items[index])) {
            break;
        }
        reg->count += 1;
    }
    reg->mutations += 1;
}
