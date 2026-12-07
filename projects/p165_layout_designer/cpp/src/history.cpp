#include "app.hpp"

namespace layout {

void history_push(State &state, const std::string &name) {
    Snapshot snap;
    snap.name = name;
    snap.grid = state.grid;
    snap.shapes = state.shapes;
    state.undo.push_back(snap);
    while (static_cast<int>(state.undo.size()) > UNDO_MAX) {
        state.undo.erase(state.undo.begin());
    }
}

std::string history_undo(State &state) {
    if (state.undo.empty()) {
        return "";
    }
    Snapshot snap = state.undo.back();
    state.undo.pop_back();
    state.grid = snap.grid;
    state.shapes = snap.shapes;
    return snap.name;
}

int history_depth(const State &state) {
    return static_cast<int>(state.undo.size());
}

}  // namespace layout
