#include "app.hpp"

#include <cmath>

static const int EMPTY = -1;

std::set<std::pair<int, int>> find_matches(const int board[BOARD_MAX][BOARD_MAX],
                                           int n) {
    std::set<std::pair<int, int>> found;
    for (int row = 0; row < n; ++row) {
        int start = 0;
        while (start < n) {
            int value = board[row][start];
            int end = start + 1;
            while (end < n && board[row][end] == value) {
                end += 1;
            }
            if (value != EMPTY && end - start >= 3) {
                for (int col = start; col < end; ++col) {
                    found.insert(std::make_pair(row, col));
                }
            }
            start = end;
        }
    }
    for (int col = 0; col < n; ++col) {
        int start = 0;
        while (start < n) {
            int value = board[start][col];
            int end = start + 1;
            while (end < n && board[end][col] == value) {
                end += 1;
            }
            if (value != EMPTY && end - start >= 3) {
                for (int row = start; row < end; ++row) {
                    found.insert(std::make_pair(row, col));
                }
            }
            start = end;
        }
    }
    return found;
}

static int next_color(Game &game) {
    uint64_t raw = game.refill_state * 1103515245ULL + 12345ULL;
    game.refill_state = raw & 0x7fffffffULL;
    return static_cast<int>((game.refill_state >> 16) % game.colors);
}

static void collapse_and_refill(Game &game) {
    for (int col = 0; col < game.n; ++col) {
        int write = game.n - 1;
        for (int row = game.n - 1; row >= 0; --row) {
            int value = game.board[row][col];
            if (value != EMPTY) {
                game.board[write][col] = value;
                write -= 1;
            }
        }
        for (int row = write; row >= 0; --row) {
            game.board[row][col] = next_color(game);
        }
    }
}

static void resolve_cascades(Game &game, MoveInfo &info) {
    int total = 0;
    int points = 0;
    int combo = 0;
    while (combo < 50) {
        std::set<std::pair<int, int>> matches =
            find_matches(game.board, game.n);
        if (matches.empty()) {
            break;
        }
        combo += 1;
        int gain = 10 * static_cast<int>(matches.size()) * combo;
        points += gain;
        game.score += gain;
        total += static_cast<int>(matches.size());
        game.cleared += static_cast<int>(matches.size());
        for (const std::pair<int, int> &cell : matches) {
            game.board[cell.first][cell.second] = EMPTY;
        }
        collapse_and_refill(game);
    }
    info.combo = combo;
    info.blocks = total;
    info.points = points;
}

bool apply_move(Game &game, int r1, int c1, int r2, int c2, MoveInfo &info,
                std::string &err) {
    if (game.game_over) {
        err = "ERR GAME_OVER";
        return false;
    }
    if (!(in_bounds(game, r1, c1) && in_bounds(game, r2, c2))) {
        err = "ERR BAD_CELL";
        return false;
    }
    if (std::abs(r1 - r2) + std::abs(c1 - c2) != 1) {
        err = "ERR NOT_ADJ";
        return false;
    }
    int first = game.board[r1][c1];
    game.board[r1][c1] = game.board[r2][c2];
    game.board[r2][c2] = first;
    if (find_matches(game.board, game.n).empty()) {
        int second = game.board[r1][c1];
        game.board[r1][c1] = game.board[r2][c2];
        game.board[r2][c2] = second;
        err = "ERR NO_MATCH";
        return false;
    }
    resolve_cascades(game, info);
    game.moves -= 1;
    game.moves_used += 1;
    game.last_combo = info.combo;
    info.level_up = false;
    if (game.score >= game.target) {
        game.level += 1;
        game.target *= 2;
        game.moves += 20;
        info.level_up = true;
    }
    if (game.moves <= 0) {
        game.moves = 0;
        game.game_over = true;
    }
    return true;
}
