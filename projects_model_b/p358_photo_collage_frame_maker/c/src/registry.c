#include "common.h"

static int compare_id(const void *left, const void *right) {
    const Photo *a = (const Photo *)left;
    const Photo *b = (const Photo *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_find(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return i;
    }
    return -1;
}

bool reg_add(Registry *reg, const Photo *photo) {
    if (reg->count >= MAX_ITEMS || reg_find(reg, photo->id) >= 0) return false;
    reg->items[reg->count++] = *photo;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    int index = reg_find(reg, id);
    if (index < 0) return false;
    for (int i = index; i + 1 < reg->count; ++i) reg->items[i] = reg->items[i + 1];
    --reg->count;
    return true;
}

int reg_collect(const Registry *reg, Photo out[]) {
    for (int i = 0; i < reg->count; ++i) out[i] = reg->items[i];
    qsort(out, (size_t)reg->count, sizeof(Photo), compare_id);
    return reg->count;
}

int reg_placed(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; ++i) if (reg->items[i].placed) ++total;
    return total;
}
