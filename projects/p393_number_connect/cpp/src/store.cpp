#include "app.hpp"

Store::Store() {
    initialized = false;
    rows = 0;
    cols = 0;
    target = 0;
}

void Store::reset(int new_rows, int new_cols, int new_target) {
    initialized = true;
    rows = new_rows;
    cols = new_cols;
    target = new_target;
    cells.assign(rows, std::vector<int>(cols, 0));
    path.clear();
}

bool Store::in_bounds(int r, int c) const {
    if (!initialized) {
        return false;
    }
    return r >= 1 && r <= rows && c >= 1 && c <= cols;
}

int Store::get(int r, int c) const {
    if (!in_bounds(r, c)) {
        return 0;
    }
    return cells[r - 1][c - 1];
}

bool Store::put(int r, int c, int value) {
    if (!in_bounds(r, c)) {
        return false;
    }
    cells[r - 1][c - 1] = value;
    return true;
}

bool Store::path_contains(int r, int c) const {
    for (std::size_t index = 0; index < path.size(); index += 1) {
        if (path[index].r == r && path[index].c == c) {
            return true;
        }
    }
    return false;
}

Pos Store::path_last() const {
    Pos empty = {0, 0};
    if (path.empty()) {
        return empty;
    }
    return path.back();
}

bool Store::push_path(int r, int c) {
    if (path.size() >= 400) {
        return false;
    }
    path.push_back({r, c});
    return true;
}

Pos Store::pop_path() {
    Pos empty = {0, 0};
    if (path.empty()) {
        return empty;
    }
    Pos last = path.back();
    path.pop_back();
    return last;
}

int Store::path_sum() const {
    int total = 0;
    for (std::size_t index = 0; index < path.size(); index += 1) {
        total += get(path[index].r, path[index].c);
    }
    return total;
}

void Store::clear() {
    initialized = false;
    rows = 0;
    cols = 0;
    target = 0;
    cells.clear();
    path.clear();
}
