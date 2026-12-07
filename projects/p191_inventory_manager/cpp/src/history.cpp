#include "app.hpp"

namespace app {

Snapshot capture(const State &state) {
    Snapshot snap;
    snap.cash = state.cash;
    snap.capacity = state.capacity;
    snap.tick = state.tick;
    snap.holding = state.holding;
    snap.cogs = state.cogs;
    snap.skus = state.skus;
    return snap;
}

void push(State &state) {
    state.history.push_back(capture(state));
    while (state.history.size() > 64) {
        state.history.erase(state.history.begin());
    }
}

void apply_snapshot(State &state, const Snapshot &snap) {
    state.cash = snap.cash;
    state.capacity = snap.capacity;
    state.tick = snap.tick + 1;
    state.holding = snap.holding;
    state.cogs = snap.cogs;
    state.skus = snap.skus;
}

std::string cmd_undo(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return ERR_ARGS;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    if (state.history.empty()) {
        return ERR_UNDO;
    }
    Snapshot snap = state.history.back();
    state.history.pop_back();
    apply_snapshot(state, snap);
    return "OK UNDO " + std::to_string(state.tick) + " " + std::to_string(state.cash);
}

}  // namespace app
