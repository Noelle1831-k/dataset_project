#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Board *a = *(const Board *const *)left;
    const Board *b = *(const Board *const *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
}

Board *reg_get(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->boards[i].id, id) == 0) {
            return &reg->boards[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Board *board) {
    if (reg_get(reg, board->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_BOARDS) { return ST_RANGE; }
    reg->boards[reg->count++] = *board;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->boards[i].id, id) == 0) {
            memmove(&reg->boards[i], &reg->boards[i + 1],
                    (size_t)(reg->count - i - 1) * sizeof(Board));
            reg->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

int reg_collect_sorted(Registry *reg, Board *out[], int cap) {
    int i;
    int count = reg->count < cap ? reg->count : cap;
    for (i = 0; i < count; i++) {
        out[i] = &reg->boards[i];
    }
    qsort(out, (size_t)count, sizeof(Board *), compare_ids);
    return count;
}

void reg_copy(Registry *dst, const Registry *src) {
    memcpy(dst, src, sizeof(Registry));
}
