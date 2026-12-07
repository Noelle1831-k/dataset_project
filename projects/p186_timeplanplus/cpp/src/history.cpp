#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

static void trimStack(std::vector<Snapshot> &stack) {
    int overflow = static_cast<int>(stack.size()) - UNDO_LIMIT;
    while (overflow > 0) {
        stack.erase(stack.begin());
        overflow -= 1;
    }
}

void pushSnapshot(AppState &state) {
    state.undo.push_back(cloneSnapshot(state));
    trimStack(state.undo);
}

std::string doUndo(AppState &state) {
    if (state.undo.empty()) {
        return "ERR NO_UNDO";
    }
    Snapshot current = cloneSnapshot(state);
    Snapshot snapshot = state.undo.back();
    state.undo.pop_back();
    state.redo.push_back(current);
    trimStack(state.redo);
    restoreSnapshot(state, snapshot);
    return "OK UNDO " + std::to_string(state.undo.size()) + " "
        + std::to_string(state.redo.size());
}

std::string doRedo(AppState &state) {
    if (state.redo.empty()) {
        return "ERR NO_REDO";
    }
    Snapshot current = cloneSnapshot(state);
    Snapshot snapshot = state.redo.back();
    state.redo.pop_back();
    state.undo.push_back(current);
    trimStack(state.undo);
    restoreSnapshot(state, snapshot);
    return "OK REDO " + std::to_string(state.undo.size()) + " "
        + std::to_string(state.redo.size());
}
