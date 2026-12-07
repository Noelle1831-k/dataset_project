#include "app.hpp"

using namespace std;

int historyAvailable(const Game &game) {
    return static_cast<int>(game.history.size());
}

int historyTrim(Game &game) {
    int overflow = static_cast<int>(game.history.size()) - MAX_HISTORY;
    while (overflow > 0) {
        game.history.erase(game.history.begin());
        overflow -= 1;
    }
    return static_cast<int>(game.history.size());
}

int historyRecord(Game &game) {
    Snapshot snapshot = game.capture();
    game.history.push_back(snapshot);
    historyTrim(game);
    return static_cast<int>(game.history.size());
}

bool historyCanUndo(const Game &game, int steps) {
    if (steps < 1 || steps > MAX_HISTORY) {
        return false;
    }
    return historyAvailable(game) >= steps;
}

bool historyUndo(Game &game, int steps) {
    if (!historyCanUndo(game, steps)) {
        return false;
    }
    Snapshot snapshot;
    for (int i = 0; i < steps; i += 1) {
        snapshot = game.history.back();
        game.history.pop_back();
    }
    game.restore(snapshot);
    return true;
}
