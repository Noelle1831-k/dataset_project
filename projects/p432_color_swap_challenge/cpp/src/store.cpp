#include "app.hpp"

void resetGame(Game &game, int w, int h, int colors, int seed, int moves, int target) {
    game.active = true;
    game.w = w;
    game.h = h;
    game.colors = colors;
    game.seed = seed;
    game.movesLeft = moves;
    game.target = target;
    game.score = 0;
    game.cleared = 0;
    game.combo = 0;
    game.maxCombo = 0;
    game.status = 0;
    game.board.assign(w * h, 0);
    game.history.clear();
    for (int r = 0; r < game.h; r += 1) {
        for (int c = 0; c < game.w; c += 1) {
            int value = nextColor(game);
            int guard = 0;
            while (guard < game.colors) {
                bool leftBad = c >= 2 && getCell(game, r, c - 1) == value &&
                    getCell(game, r, c - 2) == value;
                bool upBad = r >= 2 && getCell(game, r - 1, c) == value &&
                    getCell(game, r - 2, c) == value;
                if (!leftBad && !upBad) {
                    break;
                }
                value = (value + 1) % game.colors;
                guard += 1;
            }
            putCell(game, r, c, value);
        }
    }
}

int cellIndex(const Game &game, int r, int c) {
    return r * game.w + c;
}

bool inBounds(const Game &game, int r, int c) {
    return r >= 0 && r < game.h && c >= 0 && c < game.w;
}

int getCell(const Game &game, int r, int c) {
    return game.board[cellIndex(game, r, c)];
}

void putCell(Game &game, int r, int c, int value) {
    game.board[cellIndex(game, r, c)] = value;
}

int nextColor(Game &game) {
    game.seed = (game.seed * 73 + 41) % 1000003;
    return game.seed % game.colors;
}

Snapshot snapshotGame(const Game &game) {
    Snapshot snap;
    snap.board = game.board;
    snap.seed = game.seed;
    snap.moves = game.movesLeft;
    snap.score = game.score;
    snap.cleared = game.cleared;
    snap.combo = game.combo;
    snap.maxCombo = game.maxCombo;
    snap.status = game.status;
    return snap;
}

void restoreGame(Game &game, const Snapshot &snap) {
    game.board = snap.board;
    game.seed = snap.seed;
    game.movesLeft = snap.moves;
    game.score = snap.score;
    game.cleared = snap.cleared;
    game.combo = snap.combo;
    game.maxCombo = snap.maxCombo;
    game.status = snap.status;
}

std::vector<int> colorCounts(const Game &game) {
    std::vector<int> counts(static_cast<std::size_t>(game.colors), 0);
    for (std::size_t i = 0; i < game.board.size(); i += 1) {
        int value = game.board[i];
        if (value >= 0 && value < game.colors) {
            counts[static_cast<std::size_t>(value)] += 1;
        }
    }
    return counts;
}
