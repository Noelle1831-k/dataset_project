#include "common.h"

StatusCode reg_reset(Registry *reg, int size, int colors, int64_t moves,
                     int64_t target, int64_t seed) {
    DomBoard next;
    StatusCode status = dom_board_init(&next, size, colors, seed);
    if (status != ST_OK) {
        return status;
    }
    if (reg->has_game) {
        dom_board_free(&reg->board);
    }
    reg->board = next;
    reg->has_game = true;
    reg->moves_left = moves;
    reg->target = target;
    reg->score = 0;
    reg->cleared = 0;
    reg->max_combo = 0;
    reg->status = GS_ACTIVE;
    return ST_OK;
}

void reg_free(Registry *reg) {
    if (reg->has_game) {
        dom_board_free(&reg->board);
        reg->has_game = false;
    }
}

bool reg_in_bounds(const Registry *reg, int row, int col) {
    return reg->has_game && row >= 0 && row < reg->board.size &&
           col >= 0 && col < reg->board.size;
}

bool reg_adjacent(int r1, int c1, int r2, int c2) {
    int row_gap = r1 > r2 ? r1 - r2 : r2 - r1;
    int col_gap = c1 > c2 ? c1 - c2 : c2 - c1;
    return row_gap + col_gap == 1;
}

StatusCode reg_adopt(Registry *reg, const DomBoard *replacement) {
    DomBoard next;
    StatusCode status = dom_board_from_state(
        &next, replacement->size, replacement->colors,
        replacement->rng.state, replacement->grid);
    if (status != ST_OK) {
        return status;
    }
    if (reg->has_game) {
        dom_board_free(&reg->board);
    }
    reg->board = next;
    reg->has_game = true;
    return ST_OK;
}

StatusCode reg_snapshot(const Registry *reg, RegSnapshot *state) {
    if (!reg->has_game) {
        return ST_NO_GAME;
    }
    state->grid = (int *)malloc(
        (size_t)(reg->board.size * reg->board.size) * sizeof(int));
    if (state->grid == NULL) {
        return ST_MEM;
    }
    memcpy(state->grid, reg->board.grid,
           (size_t)(reg->board.size * reg->board.size) * sizeof(int));
    state->size = reg->board.size;
    state->colors = reg->board.colors;
    state->rng_state = reg->board.rng.state;
    state->moves_left = reg->moves_left;
    state->target = reg->target;
    state->score = reg->score;
    state->cleared = reg->cleared;
    state->max_combo = reg->max_combo;
    state->status = reg->status;
    return ST_OK;
}

void reg_snapshot_free(RegSnapshot *state) {
    if (state->grid != NULL) {
        free(state->grid);
        state->grid = NULL;
    }
}

StatusCode reg_restore(Registry *reg, const RegSnapshot *state) {
    DomBoard next;
    StatusCode status = dom_board_from_state(
        &next, state->size, state->colors, state->rng_state, state->grid);
    if (status != ST_OK) {
        return status;
    }
    if (reg->has_game) {
        dom_board_free(&reg->board);
    }
    reg->board = next;
    reg->has_game = true;
    reg->moves_left = state->moves_left;
    reg->target = state->target;
    reg->score = state->score;
    reg->cleared = state->cleared;
    reg->max_combo = state->max_combo;
    reg->status = state->status;
    return ST_OK;
}

void reg_color_counts(const Registry *reg, int64_t *counts) {
    for (int color = 0; color < reg->board.colors; color++) {
        counts[color] = 0;
    }
    for (int index = 0; index < reg->board.size * reg->board.size; index++) {
        counts[reg->board.grid[index]]++;
    }
}

int reg_cells_for_color(const Registry *reg, int color, int *rows, int *cols,
                        int capacity) {
    int count = 0;
    for (int row = 0; row < reg->board.size; row++) {
        for (int col = 0; col < reg->board.size; col++) {
            if (reg->board.grid[row * reg->board.size + col] == color &&
                count < capacity) {
                rows[count] = row;
                cols[count] = col;
                count++;
            }
        }
    }
    return count;
}
