#include "app.hpp"

void record_history(GameState &state) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(make_snapshot(state));
}

int history_depth(const GameState &state) {
    return static_cast<int>(state.history.size());
}

bool undo_state(GameState &state, int &tick_out) {
    if (state.history.empty()) {
        return false;
    }
    Snapshot saved = state.history.back();
    state.history.pop_back();
    state.level = saved.level;
    state.energy = saved.energy;
    state.max_energy = saved.max_energy;
    state.stealth = saved.stealth;
    state.position = saved.position;
    state.score = saved.score;
    state.tick = saved.tick;
    state.defeated = saved.defeated;
    state.down = saved.down;
    state.enemies = saved.enemies;
    tick_out = saved.tick;
    return true;
}

void clear_history(GameState &state) {
    state.history.clear();
}
