#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->revision = 0;
}

int reg_find(const Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->entries[i].ident, ident) == 0) return i;
    }
    return -1;
}

bool reg_contains(const Registry *reg, const char *ident) {
    return reg_find(reg, ident) >= 0;
}

Entry *reg_get(Registry *reg, const char *ident) {
    int index = reg_find(reg, ident);
    return index < 0 ? NULL : &reg->entries[index];
}

void reg_add(Registry *reg, const Entry *entry) {
    if (reg->count >= REG_CAP) return;
    reg->entries[reg->count] = *entry;
    reg->count += 1;
}

void reg_drop(Registry *reg, const char *ident) {
    int index = reg_find(reg, ident);
    if (index < 0) return;
    for (int i = index; i + 1 < reg->count; ++i) {
        reg->entries[i] = reg->entries[i + 1];
    }
    reg->count -= 1;
}

void reg_replace(Registry *reg, const Entry *entry) {
    int index = reg_find(reg, entry->ident);
    if (index >= 0) reg->entries[index] = *entry;
}

void reg_restore(Registry *reg, const Entry *entry) {
    int index = reg_find(reg, entry->ident);
    if (index >= 0) reg->entries[index] = *entry;
    else reg_add(reg, entry);
}

int64_t reg_bump(Registry *reg) {
    reg->revision += 1;
    return reg->revision;
}
