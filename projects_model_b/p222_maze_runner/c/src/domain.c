#include "common.h"

bool dom_in_bounds(int rows, int cols, int row, int col) {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

bool dom_direction(const char *dir, int *dr, int *dc) {
    if (strcmp(dir, "N") == 0) {
        *dr = -1;
        *dc = 0;
        return true;
    }
    if (strcmp(dir, "S") == 0) {
        *dr = 1;
        *dc = 0;
        return true;
    }
    if (strcmp(dir, "W") == 0) {
        *dr = 0;
        *dc = -1;
        return true;
    }
    if (strcmp(dir, "E") == 0) {
        *dr = 0;
        *dc = 1;
        return true;
    }
    return false;
}

bool dom_is_wall_cell(int64_t level, int row, int col) {
    int64_t value = (int64_t)row * 7 + (int64_t)col * 13 + level * 11;
    return value % 17 == 0;
}

bool dom_is_star_cell(int64_t level, int row, int col) {
    int64_t value = (int64_t)row * 5 + (int64_t)col * 3 + level * 7;
    return value % 23 == 0;
}

void dom_exit_cell(int rows, int cols, int *row, int *col) {
    *row = rows - 1;
    *col = cols - 1;
}

int64_t dom_manhattan(int from_row, int from_col, int to_row, int to_col) {
    int64_t dr = (int64_t)from_row - (int64_t)to_row;
    int64_t dc = (int64_t)from_col - (int64_t)to_col;
    if (dr < 0) {
        dr = -dr;
    }
    if (dc < 0) {
        dc = -dc;
    }
    return dr + dc;
}

Grid dom_build_grid(int level, int rows, int cols) {
    Grid grid;
    int row;
    int col;
    int exit_row = 0;
    int exit_col = 0;
    memset(&grid, 0, sizeof(grid));
    grid.rows = rows;
    grid.cols = cols;
    dom_exit_cell(rows, cols, &exit_row, &exit_col);
    for (row = 0; row < rows; row += 1) {
        for (col = 0; col < cols; col += 1) {
            CellKind kind = CELL_OPEN;
            bool start = row == 0 && col == 0;
            bool finish = row == exit_row && col == exit_col;
            if (!start && !finish) {
                if (dom_is_wall_cell((int64_t)level, row, col)) {
                    kind = CELL_WALL;
                } else if (dom_is_star_cell((int64_t)level, row, col)) {
                    kind = CELL_STAR;
                }
            }
            grid.cells[row * cols + col] = (unsigned char)kind;
        }
    }
    return grid;
}

CellKind dom_cell_at(const Grid *grid, int row, int col) {
    if (!dom_in_bounds(grid->rows, grid->cols, row, col)) {
        return CELL_OPEN;
    }
    return (CellKind)grid->cells[row * grid->cols + col];
}

StatusCode dom_validate_board(int64_t level, int64_t rows, int64_t cols) {
    if (level < LEVEL_MIN || level > LEVEL_MAX) {
        return ST_BAD_ARG;
    }
    if (rows < SIZE_LOWER || rows > SIZE_UPPER) {
        return ST_BAD_ARG;
    }
    if (cols < SIZE_LOWER || cols > SIZE_UPPER) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
