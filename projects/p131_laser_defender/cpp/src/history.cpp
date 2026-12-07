#include "app.hpp"

namespace history {

Snapshot capture(const GameState &state) {
    Snapshot snapshot;
    snapshot.ship = state.ship;
    snapshot.entities = state.entities;
    snapshot.tick = state.tick;
    snapshot.score = state.score;
    snapshot.kills = state.kills;
    snapshot.damage = state.damage;
    return snapshot;
}

void push(GameState &state) {
    state.history.push_back(capture(state));
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

int depth(const GameState &state) {
    return static_cast<int>(state.history.size());
}

std::string undo(GameState &state, int amount) {
    if (amount < 1 || amount > MAX_HISTORY) {
        return "ARG";
    }
    int depth_now = depth(state);
    if (amount > depth_now) {
        return "HISTORY";
    }
    Snapshot snapshot = state.history[depth_now - amount];
    state.ship = snapshot.ship;
    state.entities = snapshot.entities;
    state.tick = snapshot.tick;
    state.score = snapshot.score;
    state.kills = snapshot.kills;
    state.damage = snapshot.damage;
    state.history.erase(state.history.begin() + (depth_now - amount), state.history.end());
    return "";
}

}
