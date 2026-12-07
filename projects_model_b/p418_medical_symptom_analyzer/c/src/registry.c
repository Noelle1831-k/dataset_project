#include "common.h"

void reg_init(Registry *reg) {
    reg->n = 0;
}

int reg_count(const Registry *reg) {
    return reg->n;
}

int reg_find(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->n; i++) {
        int cmp = strcmp(reg->items[i].id, id);
        if (cmp == 0) return i;
        if (cmp > 0) return -1;
    }
    return -1;
}

Condition *reg_at(Registry *reg, int index) {
    if (index < 0 || index >= reg->n) return NULL;
    return &reg->items[index];
}

const Condition *reg_cat(const Registry *reg, int index) {
    if (index < 0 || index >= reg->n) return NULL;
    return &reg->items[index];
}

bool reg_add(Registry *reg, const Condition *cond) {
    int pos = 0;
    int i;
    while (pos < reg->n && strcmp(reg->items[pos].id, cond->id) < 0) pos++;
    if (pos < reg->n && strcmp(reg->items[pos].id, cond->id) == 0) return false;
    if (reg->n >= P418_MAX_RECORDS) return false;
    for (i = reg->n; i > pos; i--) {
        reg->items[i] = reg->items[i - 1];
    }
    reg->items[pos] = *cond;
    reg->n += 1;
    return true;
}

bool reg_replace(Registry *reg, const Condition *cond) {
    int index = reg_find(reg, cond->id);
    if (index < 0) return false;
    reg->items[index] = *cond;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    int index = reg_find(reg, id);
    int i;
    if (index < 0) return false;
    for (i = index; i + 1 < reg->n; i++) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->n -= 1;
    return true;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    memcpy(out->items, reg->items, sizeof(Condition) * (size_t)reg->n);
    out->n = reg->n;
}

void reg_restore(Registry *reg, const Registry *frame) {
    memcpy(reg->items, frame->items, sizeof(Condition) * (size_t)frame->n);
    reg->n = frame->n;
}

int reg_symptom_union(const Registry *reg, char out[][P418_MAX_SYM_LEN], int max) {
    int count = 0;
    int i;
    int j;
    int k;
    for (i = 0; i < reg->n; i++) {
        for (j = 0; j < reg->items[i].nsyms; j++) {
            int seen = 0;
            for (k = 0; k < count; k++) {
                if (strcmp(out[k], reg->items[i].syms[j]) == 0) seen = 1;
            }
            if (!seen && count < max) {
                strcpy(out[count], reg->items[i].syms[j]);
                count++;
            }
        }
    }
    for (i = 1; i < count; i++) {
        char tmp[P418_MAX_SYM_LEN];
        strcpy(tmp, out[i]);
        j = i - 1;
        while (j >= 0 && strcmp(out[j], tmp) > 0) {
            strcpy(out[j + 1], out[j]);
            j--;
        }
        strcpy(out[j + 1], tmp);
    }
    return count;
}
