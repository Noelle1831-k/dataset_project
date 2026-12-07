#include "app.hpp"

namespace {
const int MAX_HISTORY = 1000;
}

void pushSnapshot(Game &game, const Snapshot &snap) {
    if (static_cast<int>(game.history.size()) >= MAX_HISTORY) {
        game.history.erase(game.history.begin());
    }
    game.history.push_back(snap);
}

void recordSnapshot(Game &game) {
    pushSnapshot(game, snapshotGame(game));
}

int historyDepth(const Game &game) {
    return static_cast<int>(game.history.size());
}

bool hasUndo(const Game &game) {
    return game.active && !game.history.empty();
}

std::string undoGame(Game &game) {
    if (!game.active) {
        return "NOT_INITIALIZED";
    }
    if (game.history.empty()) {
        return "NO_UNDO";
    }
    Snapshot snap = game.history.back();
    game.history.pop_back();
    restoreGame(game, snap);
    return "";
}
