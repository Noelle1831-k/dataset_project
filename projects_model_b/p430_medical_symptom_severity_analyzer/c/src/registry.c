#include "common.h"
void reg_init(Registry *reg) {
    reg->capacity = 8;
    reg->count = 0;
    reg->items = (Record *)malloc(sizeof(Record) * (size_t)reg->capacity);
    if (reg->items == NULL) reg->capacity = 0;
}
void reg_free(Registry *reg) { free(reg->items); reg->items = NULL; reg->count = 0; reg->capacity = 0; }
int reg_count(const Registry *reg) { return reg->count; }
Record *reg_get(const Registry *reg, const char *rid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].rid, rid) == 0) return &reg->items[i];
    }
    return NULL;
}
int reg_add(Registry *reg, const Record *record) {
    if (reg_get(reg, record->rid) != NULL) return ST_BAD_ARG;
    if (reg->count == reg->capacity) {
        int next = reg->capacity == 0 ? 8 : reg->capacity * 2;
        Record *grown = (Record *)realloc(reg->items, sizeof(Record) * (size_t)next);
        if (grown == NULL) return ST_EMPTY;
        reg->items = grown;
        reg->capacity = next;
    }
    reg->items[reg->count++] = *record;
    return ST_OK;
}
int reg_remove(Registry *reg, const char *rid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].rid, rid) == 0) {
            reg->items[i] = reg->items[reg->count - 1];
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}
int reg_replace(Registry *reg, const Record *record) {
    Record *found = reg_get(reg, record->rid);
    if (found == NULL) return reg_add(reg, record);
    *found = *record;
    return ST_OK;
}
