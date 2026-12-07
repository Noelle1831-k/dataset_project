#include "app.hpp"

namespace history {

Snapshot capture(const GameState &state, const std::string &action) {
    Snapshot snapshot;
    snapshot.action = action;
    snapshot.initialized = state.initialized;
    snapshot.target = state.target;
    for (const Player &player : state.players) {
        snapshot.players.push_back(player.clone());
    }
    return snapshot;
}

void push(std::vector<Snapshot> &snapshots, const Snapshot &snapshot) {
    snapshots.push_back(snapshot);
}

void restore(GameState &state, const Snapshot &snapshot) {
    state.initialized = snapshot.initialized;
    state.target = snapshot.target;
    state.players = snapshot.players;
}

bool undo(std::vector<Snapshot> &snapshots, GameState &state, std::string &action) {
    if (snapshots.empty()) {
        return false;
    }
    Snapshot snapshot = snapshots.back();
    snapshots.pop_back();
    restore(state, snapshot);
    action = snapshot.action;
    return true;
}

void clear(std::vector<Snapshot> &snapshots) {
    snapshots.clear();
}

}  // namespace history
