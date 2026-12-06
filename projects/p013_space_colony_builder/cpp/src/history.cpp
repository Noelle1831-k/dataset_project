#include "app.hpp"

void history_record(std::vector<HistoryEntry> &history, const State &state,
                    const std::string &action) {
    if (static_cast<int>(history.size()) >= MAX_HISTORY) {
        history.erase(history.begin());
    }
    HistoryEntry entry;
    entry.action = action;
    entry.snapshot = state;
    history.push_back(entry);
}

bool history_undo(std::vector<HistoryEntry> &history, std::string &action,
                  State &restored) {
    if (history.empty()) {
        action.clear();
        return false;
    }
    HistoryEntry entry = history.back();
    history.pop_back();
    action = entry.action;
    restored = entry.snapshot;
    return true;
}

void history_clear(std::vector<HistoryEntry> &history) {
    history.clear();
}
