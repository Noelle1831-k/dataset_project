#include "app.hpp"

bool record(State &state, const std::string &label) {
    if (state.history.size() >= 1024) {
        return false;
    }
    Snapshot entry;
    entry.label = label;
    entry.cars = state.cars;
    entry.retired = state.retired;
    state.history.push_back(entry);
    return true;
}

bool undo(State &state, std::string &label) {
    if (state.history.empty()) {
        return false;
    }
    Snapshot entry = state.history.back();
    state.history.pop_back();
    state.cars = entry.cars;
    state.retired = entry.retired;
    label = entry.label;
    return true;
}
