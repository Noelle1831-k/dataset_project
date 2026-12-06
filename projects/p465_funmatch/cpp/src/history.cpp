#include "app.hpp"

Snapshot snapshotGame(const Game &game) {
    Snapshot snap;
    snap.state = game.state;
    snap.score = game.score;
    snap.moves = game.moves;
    snap.matches = game.matches;
    snap.streak = game.streak;
    snap.best = game.best;
    snap.pending = game.pending;
    snap.status = game.status;
    return snap;
}

void pushHistory(Game &game) {
    if (static_cast<int>(game.history.size()) >= HISTORY_LIMIT) {
        game.history.erase(game.history.begin());
    }
    game.history.push_back(snapshotGame(game));
}

bool restoreHistory(Game &game) {
    if (game.history.empty()) {
        return false;
    }
    Snapshot snap = game.history.back();
    game.history.pop_back();
    game.state = snap.state;
    game.score = snap.score;
    game.moves = snap.moves;
    game.matches = snap.matches;
    game.streak = snap.streak;
    game.best = snap.best;
    game.pending = snap.pending;
    game.status = snap.status;
    return true;
}
