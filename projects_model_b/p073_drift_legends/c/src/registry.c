#include "common.h"

void reg_init(Registry *reg) {
    reg->runs = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->runs);
    reg->runs = NULL;
    reg->count = 0;
    reg->cap = 0;
}

Run *reg_find(Registry *reg, const char *driver) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->runs[index].driver, driver) == 0) {
            return &reg->runs[index];
        }
    }
    return NULL;
}

static bool reg_reserve(Registry *reg, int wanted) {
    if (wanted <= reg->cap) {
        return true;
    }
    int next = reg->cap == 0 ? 8 : reg->cap * 2;
    while (next < wanted) {
        next *= 2;
    }
    Run *grown = realloc(reg->runs, sizeof(Run) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    reg->runs = grown;
    reg->cap = next;
    return true;
}

bool reg_put(Registry *reg, const Run *run) {
    Run *old = reg_find(reg, run->driver);
    if (old != NULL) {
        *old = *run;
        return true;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    reg->runs[reg->count] = *run;
    reg->count++;
    return true;
}

bool reg_drop(Registry *reg, const char *driver) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->runs[index].driver, driver) == 0) {
            if (index + 1 < reg->count) {
                memmove(&reg->runs[index], &reg->runs[index + 1],
                        sizeof(Run) * (size_t)(reg->count - index - 1));
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *reg, const Run *records, int count) {
    if (count > 0 && !reg_reserve(reg, count)) {
        return;
    }
    if (count > 0) {
        memcpy(reg->runs, records, sizeof(Run) * (size_t)count);
    }
    reg->count = count;
}
