#include "app.hpp"

using namespace std;

static const size_t MAX_HISTORY = 2000;

void record(State &state, const string &kind, const string &id, const Road *before) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.hasBefore = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    state.history.push_back(entry);
    if (state.history.size() > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

string undoLast(State &state) {
    if (state.history.empty()) {
        return "ERR NO_UNDO";
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    if (entry.kind == "ROAD") {
        removeRoad(state, entry.id);
    } else if (entry.hasBefore) {
        storeRoad(state, entry.before);
    }
    return "OK UNDO " + entry.kind + " " + entry.id;
}
