#include "app.hpp"

#include <algorithm>
#include <sstream>
#include <tuple>

int immediate_gain(const Game &game, int r1, int c1, int r2, int c2) {
    int board[BOARD_MAX][BOARD_MAX];
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            board[row][col] = game.board[row][col];
        }
    }
    int first = board[r1][c1];
    board[r1][c1] = board[r2][c2];
    board[r2][c2] = first;
    int blocks = static_cast<int>(find_matches(board, game.n).size());
    return blocks == 0 ? 0 : blocks * 10;
}

std::vector<Candidate> candidate_swaps(const Game &game) {
    std::vector<Candidate> candidates;
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            if (col + 1 < game.n) {
                Candidate item;
                item.gain = immediate_gain(game, row, col, row, col + 1);
                item.r1 = row;
                item.c1 = col;
                item.r2 = row;
                item.c2 = col + 1;
                if (item.gain > 0) {
                    candidates.push_back(item);
                }
            }
            if (row + 1 < game.n) {
                Candidate item;
                item.gain = immediate_gain(game, row, col, row + 1, col);
                item.r1 = row;
                item.c1 = col;
                item.r2 = row + 1;
                item.c2 = col;
                if (item.gain > 0) {
                    candidates.push_back(item);
                }
            }
        }
    }
    return candidates;
}

static bool candidate_less(const Candidate &a, const Candidate &b) {
    if (a.gain != b.gain) {
        return a.gain > b.gain;
    }
    return std::make_tuple(a.r1, a.c1, a.r2, a.c2) <
           std::make_tuple(b.r1, b.c1, b.r2, b.c2);
}

void best_moves(const Game &game, int limit, std::vector<std::string> &lines) {
    std::vector<Candidate> candidates = candidate_swaps(game);
    std::sort(candidates.begin(), candidates.end(), candidate_less);
    int selected = static_cast<int>(candidates.size());
    if (selected > limit) {
        selected = limit;
    }
    lines.clear();
    lines.push_back("BEST " + std::to_string(selected));
    for (int index = 0; index < selected; ++index) {
        const Candidate &item = candidates[index];
        std::ostringstream out;
        out << "B " << item.r1 << " " << item.c1 << " " << item.r2
            << " " << item.c2 << " " << item.gain;
        lines.push_back(out.str());
    }
}
