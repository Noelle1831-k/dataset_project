#include "app.hpp"

using namespace std;

HistoryEntry::HistoryEntry() : kind(ActionKind::Create), snapshot() {
}

HistoryEntry::HistoryEntry(ActionKind kind, const Record &snapshot)
    : kind(kind), snapshot(snapshot) {
}

void History::record(ActionKind kind, const Record &snapshot) {
    if (static_cast<int>(stack.size()) >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    stack.push_back(HistoryEntry(kind, snapshot));
}

bool History::undo(Store &store, HistoryEntry &entry) {
    if (stack.empty()) {
        return false;
    }
    entry = stack.back();
    stack.pop_back();
    if (entry.kind == ActionKind::Create) {
        Record removed;
        store.remove(entry.snapshot.id, removed);
    } else if (entry.kind == ActionKind::Delete) {
        store.insert(entry.snapshot);
    } else {
        store.replace(entry.snapshot);
    }
    return true;
}

string apply_undo(Store &store, History &history) {
    HistoryEntry entry;
    if (!history.undo(store, entry)) {
        return "ERR NO_UNDO";
    }
    string kind;
    if (entry.kind == ActionKind::Create) {
        kind = "CREATE";
    } else if (entry.kind == ActionKind::Delete) {
        kind = "DELETE";
    } else {
        kind = "UPDATE";
    }
    return "OK UNDO " + kind + " " + to_string(entry.snapshot.id);
}
