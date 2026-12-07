#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->next_id = 1;
}

void reg_restore(Registry *reg, const Structure *rows, int count) {
    reg->count = count;
    if (reg->count > MAX_STRUCTURES) {
        reg->count = MAX_STRUCTURES;
    }
    if (reg->count < 0) {
        reg->count = 0;
    }
    memcpy(reg->items, rows, sizeof(Structure) * (size_t)reg->count);
    reg->next_id = 1;
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].id >= reg->next_id) {
            reg->next_id = reg->items[index].id + 1;
        }
    }
}

const Structure *reg_get(const Registry *reg, const char *label) {
    if (label == NULL || label[0] == '\0' ||
        toupper((unsigned char)label[0]) != 'S' || label[1] == '\0') {
        return NULL;
    }
    for (size_t index = 1; label[index] != '\0'; index++) {
        if (!isdigit((unsigned char)label[index])) {
            return NULL;
        }
    }
    char *end = NULL;
    long ident = strtol(label + 1, &end, 10);
    if (end == NULL || *end != '\0' || ident < 0 || ident > INT_MAX) {
        return NULL;
    }
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].id == (int)ident) {
            return &reg->items[index];
        }
    }
    return NULL;
}

Structure *reg_add(Registry *reg, const char *kind, int level) {
    if (reg->count >= MAX_STRUCTURES) {
        return NULL;
    }
    Structure *item = &reg->items[reg->count];
    memset(item, 0, sizeof(*item));
    item->id = reg->next_id++;
    snprintf(item->kind, sizeof(item->kind), "%s", kind);
    item->level = level;
    reg->count++;
    return item;
}

int reg_count_kind(const Registry *reg, const char *kind) {
    int total = 0;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].kind, kind) == 0) {
            total++;
        }
    }
    return total;
}

i64 reg_capacity(const Registry *reg) {
    i64 total = 10;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].kind, "hab") == 0) {
            total += (i64)(8 * reg->items[index].level);
        }
    }
    return total;
}

void reg_snapshot(const Registry *reg, Structure *rows, int *count) {
    *count = reg->count;
    memcpy(rows, reg->items, sizeof(Structure) * (size_t)reg->count);
}
