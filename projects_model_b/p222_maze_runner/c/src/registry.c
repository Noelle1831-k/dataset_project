#include "common.h"

void reg_reset(Registry *reg, int level, int rows, int cols) {
    int row;
    int col;
    reg->ready = true;
    reg->level = level;
    reg->rows = rows;
    reg->cols = cols;
    reg->grid = dom_build_grid(level, rows, cols);
    reg->wall_total = 0;
    reg->remaining_count = 0;
    for (row = 0; row < rows; row += 1) {
        for (col = 0; col < cols; col += 1) {
            CellKind kind = dom_cell_at(&reg->grid, row, col);
            if (kind == CELL_WALL) {
                reg->wall_total += 1;
            } else if (kind == CELL_STAR) {
                if (reg->remaining_count < MAX_STARS) {
                    reg->remaining[reg->remaining_count].row = row;
                    reg->remaining[reg->remaining_count].col = col;
                    reg->remaining_count += 1;
                }
            }
        }
    }
    reg->star_total = (int64_t)reg->remaining_count;
    reg->row = 0;
    reg->col = 0;
    reg->steps = 0;
    reg->stars = 0;
    reg->finished = false;
    reg->moves = 0;
    reg->collects = 0;
    reg->undos = 0;
    reg->distance_count = 0;
}

bool reg_has_star(const Registry *reg, int row, int col) {
    int i;
    for (i = 0; i < reg->remaining_count; i += 1) {
        if (reg->remaining[i].row == row && reg->remaining[i].col == col) {
            return true;
        }
    }
    return false;
}

bool reg_take_star(Registry *reg, int row, int col) {
    int i;
    for (i = 0; i < reg->remaining_count; i += 1) {
        if (reg->remaining[i].row == row && reg->remaining[i].col == col) {
            int j;
            for (j = i; j + 1 < reg->remaining_count; j += 1) {
                reg->remaining[j] = reg->remaining[j + 1];
            }
            reg->remaining_count -= 1;
            return true;
        }
    }
    return false;
}

void reg_put_star(Registry *reg, int row, int col) {
    if (reg_has_star(reg, row, col)) {
        return;
    }
    if (reg->remaining_count >= MAX_STARS) {
        return;
    }
    reg->remaining[reg->remaining_count].row = row;
    reg->remaining[reg->remaining_count].col = col;
    reg->remaining_count += 1;
}

bool reg_is_wall(const Registry *reg, int row, int col) {
    if (!reg->ready || !dom_in_bounds(reg->rows, reg->cols, row, col)) {
        return false;
    }
    return dom_cell_at(&reg->grid, row, col) == CELL_WALL;
}
