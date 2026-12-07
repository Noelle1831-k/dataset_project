#include "app.hpp"

static bool placement_run(const int board[BOARD_MAX][BOARD_MAX], int row,
                          int col, int value) {
    if (col >= 2 && board[row][col - 1] == value && board[row][col - 2] == value) {
        return true;
    }
    if (row >= 2 && board[row - 1][col] == value && board[row - 2][col] == value) {
        return true;
    }
    return false;
}

bool in_bounds(const Game &game, int row, int col) {
    return row >= 0 && row < game.n && col >= 0 && col < game.n;
}

void create_game(Game &game, int n, int colors, int moves, int target) {
    game.n = n;
    game.colors = colors;
    game.score = 0;
    game.moves = moves;
    game.target = target;
    game.level = 1;
    game.cleared = 0;
    game.moves_used = 0;
    game.refill_state = 20260101ULL;
    game.last_combo = 0;
    game.game_over = false;
    game.history.count = 0;
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            int value = (row * 17 + col * 31 + row * col * 7 + 5) % colors;
            int guard = 0;
            while (guard < colors && placement_run(game.board, row, col, value)) {
                value = (value + 1) % colors;
                guard += 1;
            }
            game.board[row][col] = value;
        }
    }
}

Snapshot snapshot_game(const Game &game) {
    Snapshot saved;
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            saved.board[row][col] = game.board[row][col];
        }
    }
    saved.score = game.score;
    saved.moves = game.moves;
    saved.target = game.target;
    saved.level = game.level;
    saved.cleared = game.cleared;
    saved.moves_used = game.moves_used;
    saved.refill_state = game.refill_state;
    saved.last_combo = game.last_combo;
    saved.game_over = game.game_over;
    return saved;
}

void restore_game(Game &game, const Snapshot &saved) {
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            game.board[row][col] = saved.board[row][col];
        }
    }
    game.score = saved.score;
    game.moves = saved.moves;
    game.target = saved.target;
    game.level = saved.level;
    game.cleared = saved.cleared;
    game.moves_used = saved.moves_used;
    game.refill_state = saved.refill_state;
    game.last_combo = saved.last_combo;
    game.game_over = saved.game_over;
}
