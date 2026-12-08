#include "common.h"

bool reg_exists(const Registry *reg, const char *loop_id) {
    return reg_find_const(reg, loop_id) != NULL;
}

Loop *reg_find(Registry *reg, const char *loop_id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->loops[index].id, loop_id) == 0) {
            return &reg->loops[index];
        }
    }
    return NULL;
}

const Loop *reg_find_const(const Registry *reg, const char *loop_id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->loops[index].id, loop_id) == 0) {
            return &reg->loops[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *reg, const Loop *loop) {
    if (reg->count >= MAX_LOOPS) {
        return false;
    }
    reg->loops[reg->count] = *loop;
    reg->count++;
    return true;
}

bool reg_replace(Registry *reg, const Loop *loop) {
    Loop *existing = reg_find(reg, loop->id);
    if (existing == NULL) {
        return false;
    }
    *existing = *loop;
    return true;
}

static int compare_loop_ptr(const void *left, const void *right) {
    const Loop *const *first = (const Loop *const *)left;
    const Loop *const *second = (const Loop *const *)right;
    return strcmp((*first)->id, (*second)->id);
}

int reg_collect(const Registry *reg, const Loop **out, int cap) {
    int count = 0;
    for (int index = 0; index < reg->count && count < cap; ++index) {
        out[count++] = &reg->loops[index];
    }
    qsort((void *)out, (size_t)count, sizeof(*out), compare_loop_ptr);
    return count;
}

int reg_chord_count(const Registry *reg) {
    int total = 0;
    for (int index = 0; index < reg->count; ++index) {
        total += reg->loops[index].chord_count;
    }
    return total;
}
