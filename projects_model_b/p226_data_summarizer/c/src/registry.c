#include "common.h"

static int compare_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->id < b->id) return -1;
    if (a->id > b->id) return 1;
    return 0;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_find(const Registry *reg, int64_t id) {
    for (int i = 0; i < reg->count; i += 1) {
        if (reg->items[i].id == id) return i;
    }
    return -1;
}

const Record *reg_get(const Registry *reg, int64_t id) {
    int index = reg_find(reg, id);
    return index < 0 ? NULL : &reg->items[index];
}

StatusCode reg_add(Registry *reg, const Record *record) {
    if (reg->count >= MAX_RECORDS) return ST_CAPACITY;
    reg->items[reg->count] = *record;
    reg->count += 1;
    reg->revision += 1;
    return ST_OK;
}

void reg_update(Registry *reg, const Record *record) {
    int index = reg_find(reg, record->id);
    if (index >= 0) reg->items[index] = *record;
    reg->revision += 1;
}

void reg_remove(Registry *reg, int64_t id) {
    int index = reg_find(reg, id);
    if (index < 0) return;
    for (int i = index; i + 1 < reg->count; i += 1) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->count -= 1;
    reg->revision += 1;
}

int reg_ordered(const Registry *reg, Record *out) {
    memcpy(out, reg->items, (size_t)reg->count * sizeof(Record));
    qsort(out, (size_t)reg->count, sizeof(Record), compare_id);
    return reg->count;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
    out->count = reg->count;
    out->revision = reg->revision;
    memcpy(out->items, reg->items, (size_t)reg->count * sizeof(Record));
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    reg->count = snapshot->count;
    reg->revision = snapshot->revision;
    memcpy(reg->items, snapshot->items, (size_t)snapshot->count * sizeof(Record));
}
