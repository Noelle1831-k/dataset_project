#include "../src/app.hpp"

namespace app {

bool historyEmpty(const State &state) {
    return state.history.empty();
}

int historyTrim(State &state) {
    int removed = 0;
    while (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
        removed += 1;
    }
    return removed;
}

int historyRecord(State &state) {
    Snapshot snap = snapshotMap(state);
    state.history.push_back(snap);
    historyTrim(state);
    return static_cast<int>(state.history.size());
}

void undo(State &state) {
    ensureReady(state);
    if (historyEmpty(state)) {
        throw AppError{"EMPTY_HISTORY"};
    }
    Snapshot snap = state.history.back();
    state.history.pop_back();
    restoreMap(state, snap);
}

int historyDepth(const State &state) {
    int total = 0;
    for (std::size_t i = 0; i < state.history.size(); i += 1) {
        total += 1;
    }
    return total;
}

}
