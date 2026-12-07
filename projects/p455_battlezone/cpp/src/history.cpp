#include "app.hpp"

using namespace std;

void clearHistory(History &history) {
    history.items.clear();
}

void recordHistory(History &history, const World &snapshot,
                   const string &action) {
    if (history.items.size() >= static_cast<size_t>(MAX_HISTORY)) {
        history.items.erase(history.items.begin());
    }
    HistoryEntry entry;
    entry.snapshot = snapshot;
    entry.action = action;
    history.items.push_back(entry);
}

bool replayHistory(History &history, World &state, string &action) {
    if (history.items.empty()) {
        return false;
    }
    HistoryEntry entry = history.items.back();
    history.items.pop_back();
    state = entry.snapshot;
    action = entry.action;
    return true;
}

size_t journalSize(const History &history) {
    return history.items.size();
}
