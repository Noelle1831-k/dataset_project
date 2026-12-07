#include "app.hpp"

using namespace std;

bool dimsOk(int rows, int cols) {
    if (rows < MIN_DIM || rows > MAX_DIM) {
        return false;
    }
    if (cols < MIN_DIM || cols > MAX_DIM) {
        return false;
    }
    return true;
}

void Board::init(int rows_in, int cols_in) {
    rows = rows_in;
    cols = cols_in;
    active = true;
    for (int r = 0; r < MAX_DIM; r += 1) {
        for (int c = 0; c < MAX_DIM; c += 1) {
            cells[r][c] = 0;
        }
    }
}

bool Board::inside(int r, int c) const {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

int Board::get(int r, int c) const {
    if (!inside(r, c)) {
        return -1;
    }
    return cells[r][c];
}

void Board::put(int r, int c, int value) {
    if (value == 0) {
        cells[r][c] = 0;
    } else {
        cells[r][c] = 1;
    }
}

void Board::toggle(int r, int c) {
    cells[r][c] = 1 - cells[r][c];
}

void Board::press(int r, int c) {
    static const int dr[5] = {0, -1, 1, 0, 0};
    static const int dc[5] = {0, 0, 0, -1, 1};
    for (int k = 0; k < 5; k += 1) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (inside(nr, nc)) {
            toggle(nr, nc);
        }
    }
}

int Board::onCount() const {
    int total = 0;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            total += cells[r][c];
        }
    }
    return total;
}

void Board::copyCells(vector<vector<int>> &grid) const {
    grid.assign(rows, vector<int>(cols, 0));
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            grid[r][c] = cells[r][c];
        }
    }
}
