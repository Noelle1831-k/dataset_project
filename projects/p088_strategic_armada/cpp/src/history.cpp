#include "app.hpp"

void clearHistory(Armada &state) {
    state.hist.clear();
}

void recordHistory(Armada &state, const std::string &name) {
    if (state.hist.size() >= HISTORY_LIMIT) {
        state.hist.erase(state.hist.begin());
    }
    HistoryEntry entry;
    entry.name = name;
    entry.snap = takeSnapshot(state);
    state.hist.push_back(entry);
}

std::size_t historyDepth(const Armada &state) {
    return state.hist.size();
}

bool undoHistory(Armada &state, std::string &name) {
    if (state.hist.empty()) {
        return false;
    }
    HistoryEntry entry = state.hist.back();
    state.hist.pop_back();
    name = entry.name;
    restoreSnapshot(state, entry.snap);
    return true;
}
