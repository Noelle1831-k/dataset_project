#include "common.hpp"
using namespace std;
using namespace engine;

Registry::Registry() : grid_{}, givens_{}, row_counts_{}, col_counts_{}, box_counts_{} {}

void Registry::rebuild() {
    for (int i = 0; i < 9; ++i) {
        row_counts_[static_cast<size_t>(i)].fill(0);
        col_counts_[static_cast<size_t>(i)].fill(0);
        box_counts_[static_cast<size_t>(i)].fill(0);
    }
    for (int index = 0; index < 81; ++index) {
        int value = grid_[static_cast<size_t>(index)];
        if (value != 0) adjust(index, value, 1);
    }
}

void Registry::adjust(int index, int value, int delta) {
    int row = index / 9;
    int col = index % 9;
    int box = (row / 3) * 3 + (col / 3);
    row_counts_[static_cast<size_t>(row)][static_cast<size_t>(value)] += delta;
    col_counts_[static_cast<size_t>(col)][static_cast<size_t>(value)] += delta;
    box_counts_[static_cast<size_t>(box)][static_cast<size_t>(value)] += delta;
}

void Registry::load_cells(const vector<Cell> &cells) {
    grid_.fill(0);
    givens_.fill(false);
    for (const Cell &cell : cells) {
        int index = (cell.row - 1) * 9 + (cell.col - 1);
        grid_[static_cast<size_t>(index)] = cell.value;
        givens_[static_cast<size_t>(index)] = cell.given;
    }
    rebuild();
}

void Registry::restore_grid(const Grid &grid) {
    grid_ = grid;
    rebuild();
}

void Registry::assign(int row, int col, int value) {
    int index = (row - 1) * 9 + (col - 1);
    grid_[static_cast<size_t>(index)] = value;
    adjust(index, value, 1);
}

void Registry::clear_cell(int row, int col) {
    int index = (row - 1) * 9 + (col - 1);
    int value = grid_[static_cast<size_t>(index)];
    if (value != 0) adjust(index, value, -1);
    grid_[static_cast<size_t>(index)] = 0;
}

int Registry::value_at(int row, int col) const {
    return grid_[static_cast<size_t>((row - 1) * 9 + (col - 1))];
}

bool Registry::is_given(int row, int col) const {
    return givens_[static_cast<size_t>((row - 1) * 9 + (col - 1))];
}

bool Registry::occupied(int row, int col) const {
    return value_at(row, col) != 0;
}

bool Registry::would_conflict(int row, int col, int value) const {
    int box = ((row - 1) / 3) * 3 + ((col - 1) / 3);
    return row_counts_[static_cast<size_t>(row - 1)][static_cast<size_t>(value)] > 0 ||
           col_counts_[static_cast<size_t>(col - 1)][static_cast<size_t>(value)] > 0 ||
           box_counts_[static_cast<size_t>(box)][static_cast<size_t>(value)] > 0;
}

vector<int> Registry::candidate_values(int row, int col) const {
    vector<int> values;
    for (int value = 1; value <= 9; ++value) {
        if (!would_conflict(row, col, value)) values.push_back(value);
    }
    return values;
}

int Registry::filled() const {
    int count = 0;
    for (int value : grid_) {
        if (value != 0) ++count;
    }
    return count;
}

int Registry::conflict_units() const {
    int total = 0;
    for (int group = 0; group < 27; ++group) {
        const auto &counts = group < 9 ? row_counts_[static_cast<size_t>(group)]
                            : (group < 18 ? col_counts_[static_cast<size_t>(group - 9)]
                                          : box_counts_[static_cast<size_t>(group - 18)]);
        for (int value = 1; value <= 9; ++value) {
            if (counts[static_cast<size_t>(value)] > 1) total += counts[static_cast<size_t>(value)] - 1;
        }
    }
    return total;
}
