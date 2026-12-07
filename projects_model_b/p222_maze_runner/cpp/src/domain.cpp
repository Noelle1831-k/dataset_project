#include "common.hpp"

using namespace std;

namespace engine {

CellKind Grid::at(int row_value, int col_value) const {
    if (row_value < 0 || col_value < 0 || row_value >= rows ||
        col_value >= cols) {
        return CellKind::Open;
    }
    return cells[static_cast<size_t>(row_value) * static_cast<size_t>(cols) +
                 static_cast<size_t>(col_value)];
}

bool in_bounds(int rows, int cols, int row, int col) {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

bool direction_delta(const string &direction, Delta &out) {
    if (direction == "N") {
        out = Delta{-1, 0};
        return true;
    }
    if (direction == "S") {
        out = Delta{1, 0};
        return true;
    }
    if (direction == "W") {
        out = Delta{0, -1};
        return true;
    }
    if (direction == "E") {
        out = Delta{0, 1};
        return true;
    }
    return false;
}

bool is_wall_cell(i64 level, int row, int col) {
    return (static_cast<i64>(row) * 7 + static_cast<i64>(col) * 13 +
            level * 11) % 17 == 0;
}

bool is_star_cell(i64 level, int row, int col) {
    return (static_cast<i64>(row) * 5 + static_cast<i64>(col) * 3 +
            level * 7) % 23 == 0;
}

pair<int, int> exit_cell(int rows, int cols) {
    return make_pair(rows - 1, cols - 1);
}

i64 manhattan(int from_row, int from_col, int to_row, int to_col) {
    const i64 dr = static_cast<i64>(from_row) - static_cast<i64>(to_row);
    const i64 dc = static_cast<i64>(from_col) - static_cast<i64>(to_col);
    return std::abs(dr) + std::abs(dc);
}

Grid build_grid(i64 level, int rows, int cols) {
    Grid grid;
    grid.rows = rows;
    grid.cols = cols;
    grid.cells.assign(static_cast<size_t>(rows) * static_cast<size_t>(cols),
                      CellKind::Open);
    const pair<int, int> exit = exit_cell(rows, cols);
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            CellKind kind = CellKind::Open;
            const bool start = row == 0 && col == 0;
            const bool finish = row == exit.first && col == exit.second;
            if (start || finish) {
                kind = CellKind::Open;
            } else if (is_wall_cell(level, row, col)) {
                kind = CellKind::Wall;
            } else if (is_star_cell(level, row, col)) {
                kind = CellKind::Star;
            }
            const size_t index = static_cast<size_t>(row) *
                                      static_cast<size_t>(cols) +
                                  static_cast<size_t>(col);
            grid.cells[index] = kind;
        }
    }
    return grid;
}

Status validate_board(i64 level, i64 rows, i64 cols) {
    if (level < LEVEL_MIN || level > LEVEL_MAX) {
        return Status::BadArg;
    }
    if (rows < MIN_SIZE || rows > MAX_SIZE) {
        return Status::BadArg;
    }
    if (cols < MIN_SIZE || cols > MAX_SIZE) {
        return Status::BadArg;
    }
    return Status::Ok;
}

}  // namespace engine
