#include "common.h"

void reg_init(Registry *reg, int rows, int cols, int players, int64_t target) {
    int pid;
    memset(reg, 0, sizeof(*reg));
    reg->initialized = true;
    reg->rows = rows;
    reg->cols = cols;
    reg->player_count = players;
    reg->target = target;
    reg->turn = 1;
    for (pid = 1; pid <= players; ++pid) {
        reg->players[pid - 1].pid = pid;
    }
}

void reg_ensure(const Registry *reg, const char **error) {
    *error = reg->initialized ? NULL : "NOINIT";
}

int reg_filled(const Registry *reg) {
    int total = 0;
    int row;
    int col;
    for (row = 0; row < reg->rows; ++row) {
        for (col = 0; col < reg->cols; ++col) {
            if (reg->board[row][col].occupied) {
                ++total;
            }
        }
    }
    return total;
}

PlayerState *reg_player(Registry *reg, int pid) {
    if (pid < 1 || pid > reg->player_count) {
        return NULL;
    }
    return &reg->players[pid - 1];
}

Cell *reg_cell(Registry *reg, int row, int col) {
    if (row < 0 || col < 0 || row >= reg->rows || col >= reg->cols) {
        return NULL;
    }
    return &reg->board[row][col];
}

int reg_adjacent(Registry *reg, int row, int col, Placement *out, int cap) {
    static const int STEPS[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    int count = 0;
    int index;
    for (index = 0; index < 4 && count < cap; ++index) {
        Cell *slot = reg_cell(reg, row + STEPS[index][0], col + STEPS[index][1]);
        if (slot != NULL && slot->occupied) {
            out[count++] = slot->placement;
        }
    }
    return count;
}

int reg_run_length(Registry *reg, int row, int col, int dr, int dc, int tile) {
    int total = 0;
    int cur_row = row + dr;
    int cur_col = col + dc;
    while (cur_row >= 0 && cur_row < reg->rows && cur_col >= 0 && cur_col < reg->cols) {
        Cell *slot = reg_cell(reg, cur_row, cur_col);
        if (slot == NULL || !slot->occupied || slot->placement.tile != tile) {
            break;
        }
        ++total;
        cur_row += dr;
        cur_col += dc;
    }
    return total;
}

void reg_add_placement(Registry *reg, const Placement *placement) {
    Cell *slot = reg_cell(reg, placement->row, placement->col);
    PlayerState *state = reg_player(reg, placement->player);
    slot->occupied = true;
    slot->placement = *placement;
    state->score += placement->points;
    ++state->placements;
    if (placement->points > state->best) {
        state->best = placement->points;
    }
    if (placement->tile >= 0 && placement->tile < 5) {
        ++state->tile_counts[placement->tile];
        ++reg->tile_counts[placement->tile];
    }
    ++reg->placements;
}

Placement reg_drop_placement(Registry *reg, int row, int col) {
    Cell *slot = reg_cell(reg, row, col);
    Placement placement = slot->placement;
    PlayerState *state = reg_player(reg, placement.player);
    slot->occupied = false;
    memset(&slot->placement, 0, sizeof(slot->placement));
    state->score -= placement.points;
    --state->placements;
    if (placement.tile >= 0 && placement.tile < 5) {
        --state->tile_counts[placement.tile];
        --reg->tile_counts[placement.tile];
    }
    ++reg->removals;
    return placement;
}

void reg_snapshot(const Registry *reg, Snapshot *image) {
    *image = *reg;
}

void reg_restore(Registry *reg, const Snapshot *image) {
    *reg = *image;
}

int64_t reg_tile_count(const Registry *reg, int index) {
    if (index < 0 || index >= 5) {
        return 0;
    }
    return reg->tile_counts[index];
}
