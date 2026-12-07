#include "app.hpp"

#include <string>
#include <vector>

const int MAX_HISTORY = 16;

Snapshot takeSnapshot(const State &state) {
    Snapshot snap;
    snap.budget = state.budget;
    snap.step = state.step;
    snap.employees.clear();
    for (const Employee &emp : state.employees) {
        snap.employees.push_back(cloneEmployee(emp));
    }
    return snap;
}

void recordHistory(State &state, const std::string &label) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    HistoryEntry entry;
    entry.label = label;
    entry.snap = takeSnapshot(state);
    state.history.push_back(entry);
}

bool undoHistory(State &state, std::string &label) {
    if (state.history.empty()) {
        return false;
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    state.budget = entry.snap.budget;
    state.step = entry.snap.step;
    state.employees.clear();
    for (const Employee &emp : entry.snap.employees) {
        state.employees.push_back(cloneEmployee(emp));
    }
    label = entry.label;
    return true;
}

int historyDepth(const State &state) {
    return static_cast<int>(state.history.size());
}

void clearHistory(State &state) {
    state.history.clear();
}
