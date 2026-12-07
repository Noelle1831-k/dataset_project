#include "common.hpp"

using namespace std;

namespace engine {

void Registry::reset(int level_value, int rows_value, int cols_value) {
    ready = true;
    level = level_value;
    rows = rows_value;
    cols = cols_value;
    grid = build_grid(static_cast<i64>(level), rows, cols);
    wall_total = 0;
    remaining.clear();
    for (int row_index = 0; row_index < rows; ++row_index) {
        for (int col_index = 0; col_index < cols; ++col_index) {
            const CellKind kind = grid.at(row_index, col_index);
            if (kind == CellKind::Wall) {
                wall_total += 1;
            } else if (kind == CellKind::Star) {
                StarCell cell;
                cell.row = row_index;
                cell.col = col_index;
                remaining.push_back(cell);
            }
        }
    }
    star_total = static_cast<i64>(remaining.size());
    row = 0;
    col = 0;
    steps = 0;
    stars = 0;
    finished = false;
    moves = 0;
    collects = 0;
    undos = 0;
    collected_distances.clear();
}

bool Registry::is_wall(int row_value, int col_value) const {
    if (!ready || !in_bounds(rows, cols, row_value, col_value)) {
        return false;
    }
    return grid.at(row_value, col_value) == CellKind::Wall;
}

bool Registry::has_star(int row_value, int col_value) const {
    for (size_t i = 0; i < remaining.size(); ++i) {
        if (remaining[i].row == row_value && remaining[i].col == col_value) {
            return true;
        }
    }
    return false;
}

bool Registry::take_star(int row_value, int col_value) {
    for (size_t i = 0; i < remaining.size(); ++i) {
        if (remaining[i].row == row_value && remaining[i].col == col_value) {
            remaining.erase(remaining.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

void Registry::put_star(int row_value, int col_value) {
    if (!has_star(row_value, col_value)) {
        StarCell cell;
        cell.row = row_value;
        cell.col = col_value;
        remaining.push_back(cell);
    }
    sort(remaining.begin(), remaining.end(),
         [](const StarCell &left, const StarCell &right) {
             if (left.row != right.row) {
                 return left.row < right.row;
             }
             return left.col < right.col;
         });
}

}  // namespace engine
