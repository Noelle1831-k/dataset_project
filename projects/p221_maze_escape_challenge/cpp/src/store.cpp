#include "app.hpp"

using namespace std;

Run::Run() : run_id(0), level(0), ticks(0), moves(0) {}

Run::Run(int id, int lvl, int tick_count, int move_count)
    : run_id(id), level(lvl), ticks(tick_count), moves(move_count) {}

Maze::Maze(int lvl) : level(lvl), rows(0), cols(0), start(1, 1), exit_cell(0, 0) {
    static const int sizes[LEVEL_COUNT] = {11, 15, 19, 23, 27};
    rows = sizes[level - 1];
    cols = rows;
    grid.assign(rows, string(cols, '#'));
    exit_cell = make_pair(rows - 2, cols - 2);
    carve();
}

void Maze::carve() {
    grid[start.first][start.second] = '.';
    vector<pair<int, int> > stack;
    stack.push_back(start);
    int order[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    int rotation = (level - 1) % 4;
    while (!stack.empty()) {
        int row = stack.back().first;
        int col = stack.back().second;
        int next_row = -1;
        int next_col = -1;
        int dr = 0;
        int dc = 0;
        for (int step = 0; step < 4; ++step) {
            int slot = (step + rotation) % 4;
            int nr = row + order[slot][0] * 2;
            int nc = col + order[slot][1] * 2;
            if (nr <= 0 || nr >= rows - 1 || nc <= 0 || nc >= cols - 1) {
                continue;
            }
            if (grid[nr][nc] != '#') {
                continue;
            }
            next_row = nr;
            next_col = nc;
            dr = order[slot][0];
            dc = order[slot][1];
            break;
        }
        if (next_row < 0) {
            stack.pop_back();
            continue;
        }
        grid[row + dr][col + dc] = '.';
        grid[next_row][next_col] = '.';
        stack.push_back(make_pair(next_row, next_col));
    }
    grid[exit_cell.first][exit_cell.second] = '.';
}

Game::Game()
    : level(0), row(0), col(0), ticks(0), moves(0), completed(false), active(false) {
    levels.reserve(LEVEL_COUNT);
    for (int index = 1; index <= LEVEL_COUNT; ++index) {
        levels.push_back(Maze(index));
    }
}

const Maze *Game::maze() const {
    if (!active) {
        return nullptr;
    }
    return &levels[level - 1];
}

char Game::cell_char(int query_row, int query_col) const {
    const Maze *current = maze();
    if (current == nullptr) {
        return '#';
    }
    if (query_row == row && query_col == col) {
        return 'P';
    }
    if (query_row == current->exit_cell.first && query_col == current->exit_cell.second) {
        return 'X';
    }
    if (query_row == current->start.first && query_col == current->start.second) {
        return 'S';
    }
    return current->grid[query_row][query_col];
}
