#include "app.hpp"

void recordHistory(State &state, const std::string &command) {
    HistoryEntry entry;
    entry.command = command;
    entry.tasks = cloneTasks(state.tasks);
    entry.lastStart = state.lastStart;
    entry.lastEnd = state.lastEnd;
    entry.lastUsed = state.lastUsed;
    entry.hasPlan = state.hasPlan;
    state.history.push_back(entry);
    if (state.history.size() > static_cast<size_t>(HISTORY_LIMIT)) {
        state.history.erase(state.history.begin());
    }
}

bool undoHistory(State &state, std::string &command) {
    if (state.history.empty()) {
        return false;
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    restoreState(state, entry);
    command = entry.command;
    return true;
}
