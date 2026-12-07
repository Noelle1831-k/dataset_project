#include "app.hpp"

using namespace std;

History newHistory() {
    History history;
    return history;
}

void clearHistory(History &history) {
    history.entries.clear();
}

void recordAction(History &history, const string &label, const State &saved) {
    HistoryEntry entry;
    entry.label = label;
    entry.saved = snapshot(saved);
    history.entries.push_back(entry);
    while (static_cast<int>(history.entries.size()) > HISTORY_LIMIT) {
        history.entries.erase(history.entries.begin());
    }
}

int historyDepth(const History &history) {
    return static_cast<int>(history.entries.size());
}

string historyLast(const History &history) {
    if (history.entries.empty()) {
        return "-";
    }
    return history.entries.back().label;
}

string undoAction(History &history, State &state) {
    if (history.entries.empty()) {
        return "ERR NO_HISTORY";
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    restore(state, entry.saved);
    return "OK UNDO " + entry.label;
}
