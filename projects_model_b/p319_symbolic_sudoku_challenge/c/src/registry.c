#include "common.h"

static void reg_adjust(Registry *registry, int index, int value, int delta) {
    int row = index / SUDOKU_SIZE;
    int col = index % SUDOKU_SIZE;
    int box = (row / 3) * 3 + (col / 3);
    registry->row_counts[row][value] += delta;
    registry->col_counts[col][value] += delta;
    registry->box_counts[box][value] += delta;
}

static void reg_rebuild(Registry *registry) {
    memset(registry->row_counts, 0, sizeof(registry->row_counts));
    memset(registry->col_counts, 0, sizeof(registry->col_counts));
    memset(registry->box_counts, 0, sizeof(registry->box_counts));
    for (int index = 0; index < SUDOKU_CELLS; ++index) {
        int value = registry->grid[index];
        if (value != 0) reg_adjust(registry, index, value, 1);
    }
}

void reg_load_cells(Registry *registry, const Cell *cells) {
    memset(registry->grid, 0, sizeof(registry->grid));
    memset(registry->givens, 0, sizeof(registry->givens));
    for (int i = 0; i < SUDOKU_CELLS; ++i) {
        int index = (cells[i].row - 1) * SUDOKU_SIZE + (cells[i].col - 1);
        registry->grid[index] = cells[i].value;
        registry->givens[index] = cells[i].given;
    }
    reg_rebuild(registry);
}

void reg_restore_grid(Registry *registry, const int *grid) {
    memcpy(registry->grid, grid, sizeof(registry->grid));
    reg_rebuild(registry);
}

void reg_assign(Registry *registry, int row, int col, int value) {
    int index = (row - 1) * SUDOKU_SIZE + (col - 1);
    registry->grid[index] = value;
    reg_adjust(registry, index, value, 1);
}

void reg_clear_cell(Registry *registry, int row, int col) {
    int index = (row - 1) * SUDOKU_SIZE + (col - 1);
    int value = registry->grid[index];
    if (value != 0) reg_adjust(registry, index, value, -1);
    registry->grid[index] = 0;
}

int reg_value_at(const Registry *registry, int row, int col) {
    return registry->grid[(row - 1) * SUDOKU_SIZE + (col - 1)];
}

int reg_is_given(const Registry *registry, int row, int col) {
    return registry->givens[(row - 1) * SUDOKU_SIZE + (col - 1)] ? 1 : 0;
}

int reg_occupied(const Registry *registry, int row, int col) {
    return reg_value_at(registry, row, col) != 0;
}

int reg_would_conflict(const Registry *registry, int row, int col, int value) {
    int box = ((row - 1) / 3) * 3 + ((col - 1) / 3);
    return registry->row_counts[row - 1][value] > 0 ||
           registry->col_counts[col - 1][value] > 0 ||
           registry->box_counts[box][value] > 0;
}

int reg_candidate_values(const Registry *registry, int row, int col, int values[9]) {
    int count = 0;
    for (int value = 1; value <= 9; ++value) {
        if (!reg_would_conflict(registry, row, col, value)) values[count++] = value;
    }
    return count;
}

int reg_filled(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < SUDOKU_CELLS; ++index) {
        if (registry->grid[index] != 0) ++total;
    }
    return total;
}

int reg_conflict_units(const Registry *registry) {
    int total = 0;
    for (int group = 0; group < 9; ++group) {
        for (int value = 1; value <= 9; ++value) {
            if (registry->row_counts[group][value] > 1) total += registry->row_counts[group][value] - 1;
            if (registry->col_counts[group][value] > 1) total += registry->col_counts[group][value] - 1;
            if (registry->box_counts[group][value] > 1) total += registry->box_counts[group][value] - 1;
        }
    }
    return total;
}
