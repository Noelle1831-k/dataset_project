#include "app.hpp"

#include <cstddef>

void record(State &state, const std::string &label) {
    Snapshot entry = snapshot(state);
    entry.label = label;
    state.history.push_back(entry);
    if (state.history.size() > 16) {
        state.history.erase(state.history.begin());
    }
}

std::string undo(State &state) {
    if (state.history.empty()) {
        return "ERR NO_UNDO";
    }
    Snapshot entry = state.history.back();
    state.history.pop_back();
    restore(state, entry);
    return "OK UNDO " + std::to_string(state.history.size());
}

int depth(const State &state) {
    return static_cast<int>(state.history.size());
}

std::string last_label(const State &state) {
    if (state.history.empty()) {
        return "-";
    }
    return state.history.back().label;
}
