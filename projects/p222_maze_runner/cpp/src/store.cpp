#include "app.hpp"

Game::Game()
    : inited(false), level(1), rows(0), cols(0), pr(0), pc(0), score(0), ticks(0),
      moves(0), blocked(0), totTicks(0), totMoves(0), totBlocked(0), totStars(0),
      stars(0), completed(false), grid() {}

int Game::index(int r, int c) const {
    return r * cols + c;
}

bool Game::inBounds(int r, int c) const {
    return r >= 0 && c >= 0 && r < rows && c < cols;
}

int Game::cell(int r, int c) const {
    if (!inBounds(r, c)) {
        return WALL;
    }
    return grid[index(r, c)];
}

void Game::put(int r, int c, int kind) {
    if (inBounds(r, c)) {
        grid[index(r, c)] = kind;
    }
}

void Game::resetLevel(int newRows, int newCols) {
    rows = newRows;
    cols = newCols;
    grid.assign(rows * cols, OPEN);
    put(rows - 1, cols - 1, EXIT);
    pr = 0;
    pc = 0;
    ticks = 0;
    moves = 0;
    blocked = 0;
    stars = 0;
    completed = false;
}

int Game::countStars() const {
    int total = 0;
    for (int kind : grid) {
        if (kind == STAR) {
            total += 1;
        }
    }
    return total;
}

void Game::exitPos(int *row, int *col) const {
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            if (grid[index(r, c)] == EXIT) {
                *row = r;
                *col = c;
                return;
            }
        }
    }
    *row = -1;
    *col = -1;
}

std::vector<int> Game::distances() const {
    std::vector<int> field(rows * cols, UNREACHABLE);
    if (rows <= 0 || cols <= 0) {
        return field;
    }
    field[index(pr, pc)] = 0;
    std::vector<int> queueR;
    std::vector<int> queueC;
    queueR.push_back(pr);
    queueC.push_back(pc);
    int head = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    while (head < static_cast<int>(queueR.size())) {
        int r = queueR[head];
        int c = queueC[head];
        head += 1;
        int base = field[index(r, c)];
        for (int k = 0; k < 4; k += 1) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (!inBounds(nr, nc)) {
                continue;
            }
            int pos = index(nr, nc);
            if (field[pos] != UNREACHABLE || grid[pos] == WALL) {
                continue;
            }
            field[pos] = base + 1;
            queueR.push_back(nr);
            queueC.push_back(nc);
        }
    }
    return field;
}
