#include "app.hpp"

bool compareCells(const Cell &left, const Cell &right) {
    if (left.cost != right.cost) {
        return left.cost > right.cost;
    }
    if (left.r != right.r) {
        return left.r < right.r;
    }
    if (left.c != right.c) {
        return left.c < right.c;
    }
    return false;
}

std::vector<Cell> collectRanked(const Board &board) {
    std::vector<Cell> cells;
    for (int r = 0; r < board.rows; r += 1) {
        for (int c = 0; c < board.cols; c += 1) {
            Cell cell;
            cell.r = r;
            cell.c = c;
            cell.cost = board.cost[r][c];
            cells.push_back(cell);
        }
    }
    std::vector<Cell> ordered;
    for (size_t i = 0; i < cells.size(); i += 1) {
        size_t pos = ordered.size();
        while (pos > 0 && compareCells(cells[i], ordered[pos - 1])) {
            pos -= 1;
        }
        ordered.insert(ordered.begin() + static_cast<long>(pos), cells[i]);
    }
    return ordered;
}

int clampRank(int k, int total) {
    return k > total ? total : k;
}

std::string rankQuery(const Board &board, int k) {
    if (k < 1) {
        return "ERR RANGE";
    }
    int total = board.rows * board.cols;
    std::vector<Cell> ordered = collectRanked(board);
    int emit = clampRank(k, total);
    std::ostringstream out;
    out << "OK RANK " << emit;
    int index = 0;
    while (index < emit) {
        out << " " << ordered[index].r << " " << ordered[index].c << " "
            << ordered[index].cost;
        index += 1;
    }
    return out.str();
}
