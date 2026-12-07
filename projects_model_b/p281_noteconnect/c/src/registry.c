#include "common.h"

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    for (size_t index = 0; index < reg->count; ++index) {
        dom_note_free(&reg->items[index]);
    }
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

bool reg_has(const Registry *reg, const char *id) {
    return reg_find((Registry *)reg, id) != NULL;
}

Note *reg_find(Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Note *note) {
    if (reg->count == reg->cap) {
        size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
        Note *grown = (Note *)realloc(reg->items, next * sizeof(Note));
        if (grown == NULL) {
            return ST_BAD_ARG;
        }
        reg->items = grown;
        reg->cap = next;
    }
    dom_note_clone(note, &reg->items[reg->count]);
    ++reg->count;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            dom_note_free(&reg->items[index]);
            for (size_t move = index + 1; move < reg->count; ++move) {
                reg->items[move - 1] = reg->items[move];
            }
            --reg->count;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

void reg_clone(const Registry *reg, NoteVec *target) {
    target->items = NULL;
    target->count = 0;
    target->cap = 0;
    if (reg->count == 0) {
        return;
    }
    target->items = (Note *)malloc(reg->count * sizeof(Note));
    if (target->items == NULL) {
        return;
    }
    target->cap = reg->count;
    for (size_t index = 0; index < reg->count; ++index) {
        dom_note_clone(&reg->items[index], &target->items[index]);
        ++target->count;
    }
}

void reg_restore(Registry *reg, NoteVec *snapshot) {
    reg_free(reg);
    reg->items = snapshot->items;
    reg->count = snapshot->count;
    reg->cap = snapshot->cap;
    snapshot->items = NULL;
    snapshot->count = 0;
    snapshot->cap = 0;
}
