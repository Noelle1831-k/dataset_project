#include "app.hpp"

using namespace std;

void history_push(Store &store, const string &kind, const string &id,
                  const Snapshot *snap) {
    if ((int)store.history.size() >= MAX_UNDO) {
        store.history.erase(store.history.begin());
    }
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.has_snap = snap != NULL;
    if (snap != NULL) {
        entry.snap = *snap;
    }
    store.history.push_back(entry);
}

size_t history_depth(const Store &store) {
    return store.history.size();
}

vector<string> history_undo(Store &store, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (history_depth(store) == 0) {
        return vector<string>{"ERR NO_UNDO"};
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    if (entry.kind == "LEVEL") {
        store_remove(store, entry.id);
        return vector<string>{"UNDO LEVEL " + entry.id};
    }
    Level *level = store_get(store, entry.id);
    if (level == NULL) {
        return vector<string>{"ERR NO_LEVEL"};
    }
    restore_level(*level, entry.snap);
    if (entry.kind == "ANSWER") {
        return vector<string>{"UNDO ANSWER " + entry.id};
    }
    return vector<string>{"UNDO HINT " + entry.id};
}
