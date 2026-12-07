#include "common.hpp"

using namespace std;
using namespace engine;

Board engine::dom_board(int rows, int cols, int level, int colors) {
    Board board;
    board.rows = rows;
    board.cols = cols;
    board.level = level;
    board.colors = colors;
    board.moves = 6 + level * 2;
    board.target = level * 220;
    board.grid.assign(rows, vector<int>(cols, 0));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            board.grid[r][c] = ((r / 2) * 3 + (c / 2) * 5 + level) % colors + 1;
        }
    }
    return board;
}

Board engine::dom_clone(const Board &board) {
    return board;
}

bool engine::dom_in_bounds(const Board &board, int row, int col) {
    return row >= 0 && row < board.rows && col >= 0 && col < board.cols;
}

int engine::dom_color_at(const Board &board, int row, int col) {
    return dom_in_bounds(board, row, col) ? board.grid[row][col] : 0;
}

int engine::dom_clear_component(Board &board, int row, int col) {
    int color = board.grid[row][col];
    vector<pair<int, int>> stack;
    vector<char> seen(static_cast<size_t>(board.rows * board.cols), 0);
    stack.push_back({row, col});
    seen[static_cast<size_t>(row * board.cols + col)] = 1;
    int cleared = 0;
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    while (!stack.empty()) {
        pair<int, int> current = stack.back();
        stack.pop_back();
        board.grid[current.first][current.second] = 0;
        ++cleared;
        for (int dir = 0; dir < 4; ++dir) {
            int nr = current.first + dr[dir];
            int nc = current.second + dc[dir];
            if (!dom_in_bounds(board, nr, nc)) continue;
            size_t index = static_cast<size_t>(nr * board.cols + nc);
            if (!seen[index] && board.grid[nr][nc] == color) {
                seen[index] = 1;
                stack.push_back({nr, nc});
            }
        }
    }
    return cleared;
}

int engine::dom_empty_count(const Board &board) {
    int total = 0;
    for (const vector<int> &row : board.grid) {
        for (int value : row) {
            if (value == 0) ++total;
        }
    }
    return total;
}

Link engine::dom_link(int seq, int color, int size, i64 score, int combo) {
    Link link;
    link.seq = seq;
    link.id = "C" + to_string(seq);
    link.color = color;
    link.size = size;
    link.score = score;
    link.combo = combo;
    return link;
}
