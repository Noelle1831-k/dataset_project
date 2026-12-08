#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::isKind(char kind) {
    return kind == 'S' || kind == 'T' || kind == 'C';
}

Status engine::parseMask(const string &text, int rows, int cols,
                         vector<vector<int>> &grid) {
    vector<string> pieces;
    size_t start = 0;
    while (true) {
        size_t slash = text.find('/', start);
        if (slash == string::npos) {
            pieces.push_back(text.substr(start));
            break;
        }
        pieces.push_back(text.substr(start, slash - start));
        start = slash + 1;
    }
    if (static_cast<int>(pieces.size()) != rows) {
        return Status::Mask;
    }
    grid.assign(static_cast<size_t>(rows), vector<int>(static_cast<size_t>(cols), 0));
    int total = 0;
    for (int y = 0; y < rows; ++y) {
        if (static_cast<int>(pieces[static_cast<size_t>(y)].size()) != cols) {
            return Status::Mask;
        }
        for (int x = 0; x < cols; ++x) {
            char ch = pieces[static_cast<size_t>(y)][static_cast<size_t>(x)];
            if (ch != '0' && ch != '1') {
                return Status::Mask;
            }
            grid[static_cast<size_t>(y)][static_cast<size_t>(x)] = ch == '1' ? 1 : 0;
            total += ch == '1' ? 1 : 0;
        }
    }
    return total > 0 ? Status::Ok : Status::Mask;
}

int engine::targetCount(const vector<vector<int>> &mask) {
    int total = 0;
    for (const vector<int> &row : mask) {
        for (int value : row) {
            total += value;
        }
    }
    return total;
}

vector<Cell> engine::shapeCells(char kind, int rot, int flip, int x, int y) {
    static const int square[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    static const int triangle[3][2] = {{0, 0}, {1, 0}, {0, 1}};
    static const int circle[5][2] = {{0, 1}, {1, 0}, {1, 1}, {1, 2}, {2, 1}};
    int box = 2;
    vector<Cell> base;
    if (kind == 'S') {
        for (const auto &cell : square) {
            base.push_back(Cell(cell[0], cell[1]));
        }
    } else if (kind == 'T') {
        for (const auto &cell : triangle) {
            base.push_back(Cell(cell[0], cell[1]));
        }
    } else if (kind == 'C') {
        box = 3;
        for (const auto &cell : circle) {
            base.push_back(Cell(cell[0], cell[1]));
        }
    }
    vector<Cell> output;
    for (const Cell &cell : base) {
        int cx = flip ? box - 1 - cell.first : cell.first;
        int cy = cell.second;
        for (int turn = 0; turn < rot; ++turn) {
            int nx = box - 1 - cy;
            int ny = cx;
            cx = nx;
            cy = ny;
        }
        output.push_back(Cell(x + cx, y + cy));
    }
    return output;
}

bool engine::cellsInBounds(const vector<Cell> &cells, int rows, int cols) {
    for (const Cell &cell : cells) {
        if (cell.first < 0 || cell.second < 0 || cell.first >= cols || cell.second >= rows) {
            return false;
        }
    }
    return true;
}
