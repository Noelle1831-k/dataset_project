#include "common.h"

StatusCode reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
    return ST_OK;
}

void reg_destroy(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = reg->cap = 0;
}

size_t reg_count(const Registry *reg) { return reg->count; }

bool reg_has(const Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; ++i)
        if (strcmp(reg->items[i].id, id) == 0) return true;
    return false;
}

const Element *reg_get(const Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; ++i)
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    return NULL;
}

StatusCode reg_add(Registry *reg, const Element *entry) {
    if (reg_has(reg, entry->id)) return ST_DUP;
    if (reg->count == reg->cap) {
        size_t next = reg->cap ? reg->cap * 2 : 8;
        Element *grown = (Element *)realloc(reg->items, next * sizeof(Element));
        if (!grown) return ST_BAD_ARG;
        reg->items = grown;
        reg->cap = next;
    }
    size_t pos = 0;
    while (pos < reg->count && strcmp(reg->items[pos].id, entry->id) < 0) pos += 1;
    memmove(&reg->items[pos + 1], &reg->items[pos], (reg->count - pos) * sizeof(Element));
    reg->items[pos] = *entry;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Element *entry) {
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, entry->id) == 0) {
            reg->items[i] = *entry;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            memmove(&reg->items[i], &reg->items[i + 1], (reg->count - i - 1) * sizeof(Element));
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_snapshot(const Registry *reg, Snapshot *out) {
    out->count = reg->count;
    out->items = NULL;
    if (reg->count == 0) return ST_OK;
    out->items = (Element *)malloc(reg->count * sizeof(Element));
    if (!out->items) { out->count = 0; return ST_BAD_ARG; }
    memcpy(out->items, reg->items, reg->count * sizeof(Element));
    return ST_OK;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    free(reg->items);
    reg->items = NULL;
    reg->count = snapshot->count;
    reg->cap = snapshot->count;
    if (reg->count == 0) return;
    reg->items = (Element *)malloc(reg->count * sizeof(Element));
    if (!reg->items) { reg->count = reg->cap = 0; return; }
    memcpy(reg->items, snapshot->items, reg->count * sizeof(Element));
}

int64_t reg_kind_count(const Registry *reg, const char *kind) {
    int64_t count = 0;
    for (size_t i = 0; i < reg->count; ++i)
        if (strcmp(reg->items[i].kind, kind) == 0) count += 1;
    return count;
}

size_t reg_layer_count(const Registry *reg, int64_t layer) {
    size_t count = 0;
    for (size_t i = 0; i < reg->count; ++i)
        if (reg->items[i].layer == layer) count += 1;
    return count;
}
