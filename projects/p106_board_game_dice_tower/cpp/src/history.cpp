#include "app.hpp"

using namespace std;

void pushHistory(State &state, const string &kind, int ref) {
    Snapshot snapshot;
    snapshot.kind = kind;
    snapshot.ref = ref;
    snapshot.sides = state.sides;
    snapshot.dice = state.dice;
    snapshot.levels = state.levels;
    snapshot.rng = state.rng;
    snapshot.nextId = state.nextId;
    snapshot.count = static_cast<int>(state.rolls.size());
    state.history.push_back(snapshot);
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

bool undo(State &state, Snapshot &snapshot) {
    if (state.history.empty()) {
        return false;
    }
    snapshot = state.history.back();
    state.history.pop_back();
    state.sides = snapshot.sides;
    state.dice = snapshot.dice;
    state.levels = snapshot.levels;
    state.rng = snapshot.rng;
    state.nextId = snapshot.nextId;
    if (snapshot.count < static_cast<int>(state.rolls.size())) {
        state.rolls.erase(state.rolls.begin() + snapshot.count, state.rolls.end());
    }
    return true;
}
