#include "app.hpp"

#include <algorithm>
#include <cstdlib>

namespace {
void collapseAndRefill(Game &game, const std::vector<int> &marks) {
    for (std::size_t i = 0; i < marks.size(); i += 1) {
        game.board[static_cast<std::size_t>(marks[i])] = -1;
    }
    for (int c = 0; c < game.w; c += 1) {
        int write = game.h - 1;
        for (int r = game.h - 1; r >= 0; r -= 1) {
            int value = game.board[static_cast<std::size_t>(r * game.w + c)];
            if (value >= 0) {
                game.board[static_cast<std::size_t>(write * game.w + c)] = value;
                write -= 1;
            }
        }
        for (int r = write; r >= 0; r -= 1) {
            game.board[static_cast<std::size_t>(r * game.w + c)] = nextColor(game);
        }
    }
}
}

void updateStatus(Game &game) {
    if (game.cleared >= game.target) {
        game.status = 1;
    } else if (game.movesLeft <= 0) {
        game.status = 2;
    } else {
        game.status = 0;
    }
}

void resolveCascades(Game &game, int &removed, int &gained, int &chain) {
    removed = 0;
    gained = 0;
    chain = 0;
    while (chain < 100) {
        std::vector<int> marks = markMatches(game.board, game.w, game.h);
        if (marks.empty()) {
            break;
        }
        chain += 1;
        int count = static_cast<int>(marks.size());
        removed += count;
        gained += count * 100 * chain;
        collapseAndRefill(game, marks);
    }
    if (chain > 0) {
        game.cleared += removed;
        game.score += gained;
        game.combo = chain;
        if (chain > game.maxCombo) {
            game.maxCombo = chain;
        }
    }
}

std::string attemptSwap(Game &game, int r1, int c1, int r2, int c2, SwapResult &result) {
    result.ok = false;
    if (!game.active) {
        return "NOT_INITIALIZED";
    }
    if (game.status == 1) {
        return "WON";
    }
    if (game.status == 2) {
        return "GAME_OVER";
    }
    if (!inBounds(game, r1, c1) || !inBounds(game, r2, c2)) {
        return "OUT_OF_BOUNDS";
    }
    if (getCell(game, r1, c1) == getCell(game, r2, c2)) {
        return "SAME_COLOR";
    }
    if (std::abs(r1 - r2) + std::abs(c1 - c2) != 1) {
        return "NOT_ADJACENT";
    }
    Snapshot before = snapshotGame(game);
    int i1 = cellIndex(game, r1, c1);
    int i2 = cellIndex(game, r2, c2);
    std::swap(game.board[static_cast<std::size_t>(i1)],
              game.board[static_cast<std::size_t>(i2)]);
    if (markMatches(game.board, game.w, game.h).empty()) {
        std::swap(game.board[static_cast<std::size_t>(i1)],
                  game.board[static_cast<std::size_t>(i2)]);
        return "NO_MATCH";
    }
    pushSnapshot(game, before);
    game.movesLeft -= 1;
    resolveCascades(game, result.removed, result.gained, result.chain);
    updateStatus(game);
    result.score = game.score;
    result.moves = game.movesLeft;
    result.status = game.status;
    result.code = "";
    result.ok = true;
    return "";
}

std::string paintCell(Game &game, int r, int c, int color) {
    if (!game.active) {
        return "NOT_INITIALIZED";
    }
    if (game.status == 1) {
        return "WON";
    }
    if (game.status == 2) {
        return "GAME_OVER";
    }
    if (!inBounds(game, r, c)) {
        return "OUT_OF_BOUNDS";
    }
    if (color < 0 || color >= game.colors) {
        return "BAD_COLOR";
    }
    recordSnapshot(game);
    putCell(game, r, c, color);
    return "";
}
