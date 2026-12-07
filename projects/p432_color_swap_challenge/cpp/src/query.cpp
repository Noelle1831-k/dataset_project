#include "app.hpp"

std::vector<int> markMatches(const std::vector<int> &board, int w, int h) {
    std::vector<char> marks(static_cast<std::size_t>(w * h), 0);
    for (int r = 0; r < h; r += 1) {
        int c = 0;
        while (c < w) {
            int value = board[static_cast<std::size_t>(r * w + c)];
            int end = c + 1;
            while (end < w && board[static_cast<std::size_t>(r * w + end)] == value) {
                end += 1;
            }
            if (value >= 0 && end - c >= 3) {
                for (int k = c; k < end; k += 1) {
                    marks[static_cast<std::size_t>(r * w + k)] = 1;
                }
            }
            c = end;
        }
    }
    for (int c = 0; c < w; c += 1) {
        int r = 0;
        while (r < h) {
            int value = board[static_cast<std::size_t>(r * w + c)];
            int end = r + 1;
            while (end < h && board[static_cast<std::size_t>(end * w + c)] == value) {
                end += 1;
            }
            if (value >= 0 && end - r >= 3) {
                for (int k = r; k < end; k += 1) {
                    marks[static_cast<std::size_t>(k * w + c)] = 1;
                }
            }
            r = end;
        }
    }
    std::vector<int> result;
    for (int i = 0; i < w * h; i += 1) {
        if (marks[static_cast<std::size_t>(i)] != 0) {
            result.push_back(i);
        }
    }
    return result;
}

int countMatches(const std::vector<int> &board, int w, int h) {
    return static_cast<int>(markMatches(board, w, h).size());
}

std::vector<Candidate> availableSwaps(const Game &game) {
    std::vector<Candidate> candidates;
    int dr[2] = {0, 1};
    int dc[2] = {1, 0};
    for (int r = 0; r < game.h; r += 1) {
        for (int c = 0; c < game.w; c += 1) {
            for (int d = 0; d < 2; d += 1) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= game.h || nc >= game.w) {
                    continue;
                }
                if (getCell(game, r, c) == getCell(game, nr, nc)) {
                    continue;
                }
                std::vector<int> trial = game.board;
                int a = r * game.w + c;
                int b = nr * game.w + nc;
                int temp = trial[static_cast<std::size_t>(a)];
                trial[static_cast<std::size_t>(a)] = trial[static_cast<std::size_t>(b)];
                trial[static_cast<std::size_t>(b)] = temp;
                int matched = countMatches(trial, game.w, game.h);
                if (matched > 0) {
                    Candidate item;
                    item.r1 = r;
                    item.c1 = c;
                    item.r2 = nr;
                    item.c2 = nc;
                    item.matches = matched;
                    candidates.push_back(item);
                }
            }
        }
    }
    return candidates;
}
