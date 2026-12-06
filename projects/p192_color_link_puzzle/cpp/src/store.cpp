#include "app.hpp"

Game create_game() {
    Game game;
    return game;
}

void reset_game(Game &game, int rows, int cols) {
    game.rows = rows;
    game.cols = cols;
    game.initialized = true;
    game.board.assign(rows, vector<int>(cols, 0));
    game.score = 0;
    game.moves = 0;
    game.adds = 0;
    game.links = 0;
    game.history.clear();
}

bool inside(const Game &game, int row, int col) {
    return row >= 0 && row < game.rows && col >= 0 && col < game.cols;
}

int get_cell(const Game &game, int row, int col) {
    if (!inside(game, row, col)) {
        return -1;
    }
    return game.board[row][col];
}

void set_cell(Game &game, int row, int col, int value) {
    if (inside(game, row, col)) {
        game.board[row][col] = value;
    }
}

int filled_count(const Game &game) {
    int total = 0;
    for (int row = 0; row < game.rows; row += 1) {
        for (int col = 0; col < game.cols; col += 1) {
            if (game.board[row][col] != 0) {
                total += 1;
            }
        }
    }
    return total;
}

int empty_count(const Game &game) {
    return game.rows * game.cols - filled_count(game);
}

map<int, int> color_counts(const Game &game) {
    map<int, int> counts;
    for (int row = 0; row < game.rows; row += 1) {
        for (int col = 0; col < game.cols; col += 1) {
            int color = game.board[row][col];
            if (color != 0) {
                counts[color] += 1;
            }
        }
    }
    return counts;
}

Snapshot make_snapshot(const Game &game) {
    Snapshot snap;
    snap.rows = game.rows;
    snap.cols = game.cols;
    snap.initialized = game.initialized;
    snap.board = game.board;
    snap.score = game.score;
    snap.moves = game.moves;
    snap.adds = game.adds;
    snap.links = game.links;
    return snap;
}

void restore_snapshot(Game &game, const Snapshot &snap) {
    game.rows = snap.rows;
    game.cols = snap.cols;
    game.initialized = snap.initialized;
    game.board = snap.board;
    game.score = snap.score;
    game.moves = snap.moves;
    game.adds = snap.adds;
    game.links = snap.links;
}
