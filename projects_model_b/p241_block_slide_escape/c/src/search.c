#include "common.h"

static int cmp_rank(const void *left, const void *right) {
    const BlockView *a = (const BlockView *)left;
    const BlockView *b = (const BlockView *)right;
    if (a->row != b->row) return a->row < b->row ? -1 : 1;
    if (a->col != b->col) return a->col < b->col ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

static int cmp_near(const void *left, const void *right) {
    const BlockView *a = (const BlockView *)left;
    const BlockView *b = (const BlockView *)right;
    if (a->distance != b->distance) return a->distance < b->distance ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

static int cmp_col(const void *left, const void *right) {
    const BlockView *a = (const BlockView *)left;
    const BlockView *b = (const BlockView *)right;
    if (a->col != b->col) return a->col < b->col ? -1 : 1;
    if (a->row != b->row) return a->row < b->row ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

const char *srch_cell_kind(const Board *board, const Registry *reg, int row, int col) {
    if (!dom_in_bounds(board, row, col)) return "WALL";
    if (row == board->player.row && col == board->player.col) return "PLAYER";
    if (reg_at(reg, row, col) != 0) return "BLOCK";
    if (row == board->exit_pos.row && col == board->exit_pos.col) return "EXIT";
    return "EMPTY";
}

int srch_sorted(const Registry *reg, BlockView *out, int cap) {
    int count = reg->count;
    if (count > cap) count = cap;
    for (int i = 0; i < count; ++i) {
        out[i].id = reg->ids[i];
        out[i].row = reg->positions[i].row;
        out[i].col = reg->positions[i].col;
        out[i].distance = 0;
    }
    qsort(out, (size_t)count, sizeof(BlockView), cmp_rank);
    return count;
}

int srch_near(const Registry *reg, int row, int col, int radius, int limit,
              BlockView *out, int cap) {
    int count = 0;
    for (int i = 0; i < reg->count && count < cap; ++i) {
        int dr = reg->positions[i].row - row;
        int dc = reg->positions[i].col - col;
        if (dr < 0) dr = -dr;
        if (dc < 0) dc = -dc;
        int distance = dr + dc;
        if (distance <= radius) {
            out[count].id = reg->ids[i];
            out[count].row = reg->positions[i].row;
            out[count].col = reg->positions[i].col;
            out[count].distance = distance;
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(BlockView), cmp_near);
    if (count > limit) count = limit;
    return count;
}

int srch_top(const Registry *reg, const char *key, int limit, BlockView *out, int cap) {
    int count = reg->count;
    if (count > cap) count = cap;
    for (int i = 0; i < count; ++i) {
        out[i].id = reg->ids[i];
        out[i].row = reg->positions[i].row;
        out[i].col = reg->positions[i].col;
        out[i].distance = 0;
    }
    if (strcmp(key, "col") == 0) {
        qsort(out, (size_t)count, sizeof(BlockView), cmp_col);
    } else {
        qsort(out, (size_t)count, sizeof(BlockView), cmp_rank);
    }
    if (count > limit) count = limit;
    return count;
}
