#include "app.hpp"

void historyReset(TeamState& state) {
    state.undoStack.clear();
}

void historyPush(TeamState& state) {
    state.undoStack.push_back(cloneState(state));
    while (static_cast<int>(state.undoStack.size()) > MAX_DEPTH) {
        state.undoStack.erase(state.undoStack.begin());
    }
}

bool historyPop(TeamState& state, Snapshot& out) {
    if (state.undoStack.empty()) {
        return false;
    }
    out = state.undoStack.back();
    state.undoStack.pop_back();
    return true;
}

int historyRestore(TeamState& state, const Snapshot& snap) {
    state.budget = snap.budget;
    state.rosterLimit = snap.rosterLimit;
    state.tick = snap.tick;
    state.points = snap.points;
    state.wins = snap.wins;
    state.draws = snap.draws;
    state.losses = snap.losses;
    state.matches = snap.matches;
    state.players = snap.players;
    return static_cast<int>(state.players.size());
}

int historyDepth(const TeamState& state) {
    return static_cast<int>(state.undoStack.size());
}
