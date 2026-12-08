#include "common.h"

static int reg_status_index(const char *status) {
    if (strcmp(status, "FREE") == 0) return 0;
    if (strcmp(status, "BUSY") == 0) return 1;
    if (strcmp(status, "HEAVY") == 0) return 2;
    return 3;
}

StatusCode reg_add(Registry *reg, const Segment *segment) {
    if (reg->count >= SEG_CAP) {
        return ST_RANGE;
    }
    if (reg_get(reg, segment->id) != NULL) {
        return ST_DUP;
    }
    reg->items[reg->count] = *segment;
    reg->count += 1;
    return ST_OK;
}

const Segment *reg_get(const Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_remove(Registry *reg, const char *id, Segment *removed) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            *removed = reg->items[index];
            for (size_t move = index + 1; move < reg->count; ++move) {
                reg->items[move - 1] = reg->items[move];
            }
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_restore(Registry *reg, const Segment *segment) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, segment->id) == 0) {
            reg->items[index] = *segment;
            return;
        }
    }
    if (reg->count < SEG_CAP) {
        reg->items[reg->count] = *segment;
        reg->count += 1;
    }
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

size_t reg_all(const Registry *reg, Segment *out, size_t capacity) {
    size_t emitted = reg->count < capacity ? reg->count : capacity;
    for (size_t index = 0; index < emitted; ++index) {
        out[index] = reg->items[index];
    }
    return emitted;
}

void reg_status_counts(const Registry *reg, int counts[4]) {
    for (size_t index = 0; index < 4; ++index) {
        counts[index] = 0;
    }
    for (size_t index = 0; index < reg->count; ++index) {
        counts[reg_status_index(reg->items[index].status)] += 1;
    }
}
