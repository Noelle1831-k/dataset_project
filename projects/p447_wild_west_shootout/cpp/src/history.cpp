#include "app.hpp"

using namespace std;

static const size_t HISTORY_LIMIT = 20;

void History::clear() {
    snapshots.clear();
}

void History::push(const Game &game, const string &label) {
    if (snapshots.size() >= HISTORY_LIMIT) {
        snapshots.erase(snapshots.begin());
    }
    Snapshot snapshot;
    snapshot.label = label;
    snapshot.game = game;
    snapshots.push_back(snapshot);
}

string History::undo(Game &game) {
    if (snapshots.empty()) {
        return "";
    }
    Snapshot snapshot = snapshots.back();
    snapshots.pop_back();
    game = snapshot.game;
    return snapshot.label;
}

int History::depth() const {
    return static_cast<int>(snapshots.size());
}
