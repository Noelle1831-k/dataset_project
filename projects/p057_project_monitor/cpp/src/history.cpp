#include "app.hpp"

namespace pm {

void pushHistory(State &state) {
    Snapshot snap;
    snap.tick = state.tick;
    snap.budgetUsed = state.budgetUsed;
    snap.projects = state.projects;
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(snap);
}

bool undoLast(State &state) {
    if (state.history.empty()) {
        return false;
    }
    Snapshot snap = state.history.back();
    state.history.pop_back();
    state.tick = snap.tick;
    state.budgetUsed = snap.budgetUsed;
    state.projects = snap.projects;
    return true;
}

int historyDepth(const State &state) {
    return static_cast<int>(state.history.size());
}

}
