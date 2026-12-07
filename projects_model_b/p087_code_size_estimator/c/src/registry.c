#include "common.h"

#include <string.h>

static int find_index(const Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return (int)index;
        }
    }
    return -1;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

bool reg_has(const Registry *reg, const char *id) {
    return find_index(reg, id) >= 0;
}

Module *reg_get(Registry *reg, const char *id) {
    const int index = find_index(reg, id);
    return index < 0 ? NULL : &reg->items[index];
}

const Module *reg_at(const Registry *reg, size_t index) {
    return index < reg->count ? &reg->items[index] : NULL;
}

bool reg_add(Registry *reg, const Module *module) {
    if (reg->count >= MODULE_CAPACITY || reg_has(reg, module->id)) {
        return false;
    }
    reg->items[reg->count] = *module;
    reg->count += 1;
    reg->mutations += 1;
    return true;
}

void reg_put(Registry *reg, const Module *module) {
    const int index = find_index(reg, module->id);
    if (index < 0) {
        reg_add(reg, module);
        return;
    }
    reg->items[index] = *module;
    reg->mutations += 1;
}

bool reg_remove(Registry *reg, const char *id) {
    const int index = find_index(reg, id);
    if (index < 0) {
        return false;
    }
    const size_t slot = (size_t)index;
    reg->items[slot] = reg->items[reg->count - 1];
    reg->count -= 1;
    reg->mutations += 1;
    return true;
}

Snapshot reg_snapshot(const Registry *reg, const char *id) {
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    for (size_t index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            snapshot.present = true;
            snapshot.value = reg->items[index];
            break;
        }
    }
    return snapshot;
}

void reg_restore(Registry *reg, const char *id, const Snapshot *before) {
    if (before->present) {
        reg_put(reg, &before->value);
    } else {
        reg_remove(reg, id);
    }
}
