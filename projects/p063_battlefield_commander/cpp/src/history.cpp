#include "app.hpp"

void pushSnapshot(GameState &state) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    Snapshot snap;
    snap.initialized = state.initialized;
    snap.gold = state.gold;
    snap.supply = state.supply;
    snap.morale = state.morale;
    snap.turn = state.turn;
    snap.battles = state.battles;
    snap.wins = state.wins;
    snap.losses = state.losses;
    snap.units = state.units;
    state.history.push_back(snap);
}

std::string undo(GameState &state, int count) {
    if (state.history.empty()) {
        return "ERR E_NOHISTORY";
    }
    int size = static_cast<int>(state.history.size());
    int take = count;
    if (take > size) {
        take = size;
    }
    int targetIndex = size - take;
    Snapshot target = state.history[targetIndex];
    state.initialized = target.initialized;
    state.gold = target.gold;
    state.supply = target.supply;
    state.morale = target.morale;
    state.turn = target.turn;
    state.battles = target.battles;
    state.wins = target.wins;
    state.losses = target.losses;
    state.units = target.units;
    state.history.erase(state.history.begin() + targetIndex, state.history.end());
    return "OK UNDO " + std::to_string(take) + " " + std::to_string(state.turn);
}
