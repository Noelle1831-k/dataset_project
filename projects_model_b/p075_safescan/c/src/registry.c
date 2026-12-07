#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

DomRecord *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->rows[index].id, id) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

const DomRecord *reg_find_const(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->rows[index].id, id) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *reg, const DomRecord *rec) {
    if (reg_find(reg, rec->id) != NULL) {
        return false;
    }
    if (reg->count >= SC_MAX_FILES) {
        return false;
    }
    reg->rows[reg->count] = *rec;
    reg->count += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->rows[index].id, id) != 0) {
            continue;
        }
        int last = reg->count - 1;
        if (index != last) {
            reg->rows[index] = reg->rows[last];
        }
        reg->count = last;
        return true;
    }
    return false;
}

void reg_snapshot(const Registry *reg, DomRecord *rows, int *count) {
    memcpy(rows, reg->rows, sizeof(DomRecord) * (size_t)reg->count);
    *count = reg->count;
}

void reg_restore(Registry *reg, const DomRecord *rows, int count) {
    memcpy(reg->rows, rows, sizeof(DomRecord) * (size_t)count);
    reg->count = count;
}

void reg_counts(const Registry *reg, int *clean, int *suspect, int *infected, int *quarantined) {
    *clean = 0;
    *suspect = 0;
    *infected = 0;
    *quarantined = 0;
    for (int index = 0; index < reg->count; index += 1) {
        const DomRecord *rec = &reg->rows[index];
        if (rec->quarantine != 0) {
            *quarantined += 1;
        }
        if (rec->risk <= SC_CLEAN_MAX) {
            *clean += 1;
        } else if (rec->risk <= SC_SUSPECT_MAX) {
            *suspect += 1;
        } else {
            *infected += 1;
        }
    }
}
