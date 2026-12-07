#include "app.hpp"

History new_history() {
    History history;
    history.entries.clear();
    return history;
}

void clear_history(History &history) {
    history.entries.clear();
}

void push_add(History &history, int pid) {
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.pid = pid;
    entry.snap = make_player(0, "", 0, 0, 0, "");
    entry.has_snap = false;
    history.entries.push_back(entry);
}

void push_record(History &history, int pid, const Player &snapshot) {
    HistoryEntry entry;
    entry.kind = "RECORD";
    entry.pid = pid;
    entry.snap = snapshot_player(snapshot);
    entry.has_snap = true;
    history.entries.push_back(entry);
}

int history_depth(const History &history) {
    return static_cast<int>(history.entries.size());
}

HistoryEntry *peek_entry(History &history) {
    if (history.entries.empty()) {
        return nullptr;
    }
    return &history.entries.back();
}

bool drop_entry(History &history) {
    if (history.entries.empty()) {
        return false;
    }
    history.entries.pop_back();
    return true;
}

UndoResult perform_undo(Store &store, History &history) {
    UndoResult result;
    result.ok = false;
    result.pid = 0;
    if (history.entries.empty()) {
        result.kind = "EMPTY_HISTORY";
        return result;
    }
    if (!store.initialized) {
        result.kind = "NO_INIT";
        return result;
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    result.pid = entry.pid;
    result.kind = entry.kind;
    if (entry.kind == "ADD") {
        if (!remove_player(store, entry.pid)) {
            result.kind = "NO_PLAYER";
            return result;
        }
        result.ok = true;
        return result;
    }
    int index = find_index(store, entry.pid);
    if (index < 0) {
        result.kind = "NO_PLAYER";
        return result;
    }
    restore_player(store, index, entry.snap);
    result.ok = true;
    return result;
}
