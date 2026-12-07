#include "app.hpp"

#include <iostream>

const std::size_t MAX_HISTORY = 512;

void pushHistory(State &state) {
    Snapshot snapshot = snapshotState(state);
    state.history.push_back(snapshot);
    while (state.history.size() > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

void undoCommand(State &state) {
    if (state.history.empty()) {
        std::cout << "ERR NO_HISTORY\n";
        return;
    }
    Snapshot snapshot = state.history.back();
    state.history.pop_back();
    restoreState(state, snapshot);
    state.undos += 1;
    std::cout << "OK UNDO actions=" << state.ops
              << " oxygen=" << state.oxygen << "\n";
}
