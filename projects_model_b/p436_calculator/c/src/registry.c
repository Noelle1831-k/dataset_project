#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
    reg->issued = 0;
}

int64_t reg_allocate(Registry *reg) {
    reg->issued += 1;
    return reg->issued;
}

Record *reg_get(Registry *reg, int64_t rid) {
    for (int index = 0; index < REG_CAPACITY; index += 1) {
        if (reg->slots[index].used && reg->slots[index].rid == rid) {
            return &reg->slots[index];
        }
    }
    return NULL;
}

Record *reg_find(Registry *reg, const char *name) {
    for (int index = 0; index < REG_CAPACITY; index += 1) {
        if (reg->slots[index].used && strcmp(reg->slots[index].name, name) == 0) {
            return &reg->slots[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *reg, const Record *record) {
    Record *existing = reg_get(reg, record->rid);
    if (existing != NULL) {
        *existing = *record;
        existing->used = true;
        return true;
    }
    for (int index = 0; index < REG_CAPACITY; index += 1) {
        if (!reg->slots[index].used) {
            reg->slots[index] = *record;
            reg->slots[index].used = true;
            if (record->rid > reg->issued) {
                reg->issued = record->rid;
            }
            return true;
        }
    }
    return false;
}

bool reg_drop(Registry *reg, int64_t rid) {
    Record *record = reg_get(reg, rid);
    if (record == NULL) {
        return false;
    }
    record->used = false;
    return true;
}

void reg_rename(Registry *reg, Record *record, const char *new_name) {
    (void)reg;
    snprintf(record->name, sizeof(record->name), "%s", new_name);
}

int reg_count(const Registry *reg) {
    int total = 0;
    for (int index = 0; index < REG_CAPACITY; index += 1) {
        if (reg->slots[index].used) {
            total += 1;
        }
    }
    return total;
}

int reg_count_status(const Registry *reg, const char *status) {
    int total = 0;
    for (int index = 0; index < REG_CAPACITY; index += 1) {
        if (reg->slots[index].used && strcmp(reg->slots[index].status, status) == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_collect(const Registry *reg, Record *out, int cap, bool active_only) {
    int stored = 0;
    for (int64_t rid = 1; rid <= reg->issued && stored < cap; rid += 1) {
        for (int index = 0; index < REG_CAPACITY; index += 1) {
            const Record *record = &reg->slots[index];
            if (!record->used || record->rid != rid) {
                continue;
            }
            if (active_only && strcmp(record->status, STATUS_ACTIVE) != 0) {
                break;
            }
            out[stored] = *record;
            stored += 1;
            break;
        }
    }
    return stored;
}
