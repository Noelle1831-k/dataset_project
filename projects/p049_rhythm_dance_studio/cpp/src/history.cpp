#include "app.hpp"

namespace {
const size_t MAX_HISTORY = 32;

struct HistoryEntry {
    State state;
    std::string label;
};

std::vector<HistoryEntry> snapshots;
}

void clearHistory() {
    snapshots.clear();
}

void pushHistory(const State &state, const std::string &label) {
    if (snapshots.size() >= MAX_HISTORY) {
        snapshots.erase(snapshots.begin());
    }
    HistoryEntry entry;
    entry.state = state;
    entry.label = label;
    snapshots.push_back(entry);
}

bool undo(State &state, std::string &message) {
    if (snapshots.empty()) {
        return false;
    }
    HistoryEntry entry = snapshots.back();
    snapshots.pop_back();
    state = entry.state;
    message = "OK UNDO " + entry.label;
    return true;
}
