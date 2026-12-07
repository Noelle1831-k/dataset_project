#include "app.hpp"

#include <sstream>

static bool check_cell(const Game &game, int row, int col) {
    return row >= 0 && row < game.n && col >= 0 && col < game.n;
}

bool query_row(const Game &game, int row, std::string &line) {
    if (!check_cell(game, row, 0)) {
        return false;
    }
    std::ostringstream out;
    out << "ROW " << row;
    for (int col = 0; col < game.n; ++col) {
        out << " " << game.board[row][col];
    }
    line = out.str();
    return true;
}

bool query_col(const Game &game, int col, std::string &line) {
    if (!check_cell(game, 0, col)) {
        return false;
    }
    std::ostringstream out;
    out << "COL " << col;
    for (int row = 0; row < game.n; ++row) {
        out << " " << game.board[row][col];
    }
    line = out.str();
    return true;
}

bool query_cell(const Game &game, int row, int col, std::string &line) {
    if (!check_cell(game, row, col)) {
        return false;
    }
    std::ostringstream out;
    out << "CELL " << row << " " << col << " " << game.board[row][col];
    line = out.str();
    return true;
}

int count_color(const Game &game, int color) {
    if (color < 0 || color >= game.colors) {
        return -1;
    }
    int total = 0;
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            if (game.board[row][col] == color) {
                total += 1;
            }
        }
    }
    return total;
}

bool find_color(const Game &game, int color, std::vector<std::string> &lines) {
    if (color < 0 || color >= game.colors) {
        return false;
    }
    lines.clear();
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            if (game.board[row][col] == color) {
                std::ostringstream out;
                out << "F " << row << " " << col;
                lines.push_back(out.str());
            }
        }
    }
    return true;
}
