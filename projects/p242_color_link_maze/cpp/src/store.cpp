#include "app.hpp"

Store::Store() {
    rows = 0;
    cols = 0;
    inited = false;
    links.resize(MAX_COLOR + 1);
}

void Store::reset(int row_count, int col_count) {
    rows = row_count;
    cols = col_count;
    inited = true;
    cells.assign(rows * cols, 0);
    anchors.clear();
    links.clear();
    links.resize(MAX_COLOR + 1);
    history.clear();
}

int Store::index(int r, int c) const {
    return (r - 1) * cols + (c - 1);
}

int Store::get(int r, int c) const {
    return cells[index(r, c)];
}

void Store::put(int r, int c, int color) {
    cells[index(r, c)] = color;
}

int Store::anchor_count(int color) const {
    int total = 0;
    for (std::size_t i = 0; i < anchors.size(); i += 1) {
        if (anchors[i].color == color) {
            total += 1;
        }
    }
    return total;
}

bool Store::add_anchor(int color, int r, int c) {
    if (static_cast<int>(anchors.size()) >= MAX_ANCHORS) {
        return false;
    }
    if (anchor_count(color) >= 2) {
        return false;
    }
    Anchor entry;
    entry.color = color;
    entry.r = r;
    entry.c = c;
    anchors.push_back(entry);
    return true;
}

bool Store::remove_anchor(int color, int r, int c) {
    for (std::size_t i = 0; i < anchors.size(); i += 1) {
        if (anchors[i].color == color && anchors[i].r == r &&
            anchors[i].c == c) {
            anchors.erase(anchors.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

std::vector<Coord> Store::anchors_of(int color) const {
    std::vector<Coord> out;
    for (std::size_t i = 0; i < anchors.size(); i += 1) {
        if (anchors[i].color == color) {
            Coord cell;
            cell.r = anchors[i].r;
            cell.c = anchors[i].c;
            out.push_back(cell);
        }
    }
    return out;
}

bool Store::has_link(int color) const {
    return !links[color].empty();
}

void Store::set_link(int color, const std::vector<Coord> &path) {
    links[color] = path;
}

void Store::clear_link(int color) {
    links[color].clear();
}

int Store::link_len(int color) const {
    return static_cast<int>(links[color].size());
}

int Store::covered() const {
    int total = 0;
    for (std::size_t i = 0; i < cells.size(); i += 1) {
        if (cells[i] != 0) {
            total += 1;
        }
    }
    return total;
}

std::vector<Coord> Store::color_cells(int color) const {
    std::vector<Coord> out;
    for (int r = 1; r <= rows; r += 1) {
        for (int c = 1; c <= cols; c += 1) {
            if (get(r, c) == color) {
                Coord cell;
                cell.r = r;
                cell.c = c;
                out.push_back(cell);
            }
        }
    }
    return out;
}

void Store::push_history(const HistoryEntry &entry) {
    if (static_cast<int>(history.size()) >= MAX_PATH) {
        history.erase(history.begin());
    }
    history.push_back(entry);
}

bool Store::pop_history(HistoryEntry &entry) {
    if (history.empty()) {
        return false;
    }
    entry = history.back();
    history.pop_back();
    return true;
}
