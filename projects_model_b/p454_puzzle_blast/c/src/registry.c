#include "common.h"

void reg_init(Registry *reg, GameState *state) {
    reg->state = state;
}

int reg_cell(const Registry *reg, int x, int y) {
    const GameState *state = reg->state;
    return state->board[y * state->width + x];
}

i64 reg_count_color(const Registry *reg, int color) {
    const GameState *state = reg->state;
    i64 total = 0;
    for (int index = 0; index < state->width * state->height; index += 1) {
        if (state->board[index] == color) {
            total += 1;
        }
    }
    return total;
}

i64 reg_cells(const Registry *reg) {
    return (i64)reg->state->width * reg->state->height;
}

i64 reg_basis_points(const Registry *reg, i64 count) {
    i64 total = reg_cells(reg);
    if (total == 0) {
        return 0;
    }
    return count * 10000 / total;
}

i64 reg_cleared(const Registry *reg, int color) {
    const GameState *state = reg->state;
    if (color < 0 || color > state->colors) {
        return 0;
    }
    return state->cleared[color];
}
