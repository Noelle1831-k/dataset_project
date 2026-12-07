#include "app.hpp"

void history_record(State &state) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(state.quests);
}

bool history_undo(State &state) {
    if (state.history.empty()) {
        return false;
    }
    state.quests = state.history.back();
    state.history.pop_back();
    return true;
}

void history_clear(State &state) {
    state.history.clear();
}

bool history_available(const State &state) {
    return !state.history.empty();
}

std::size_t history_depth(const State &state) {
    return state.history.size();
}

std::size_t latest_snapshot_size(const State &state) {
    if (state.history.empty()) {
        return 0;
    }
    return state.history.back().size();
}
