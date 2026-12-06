#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

static const int MAX_HISTORY = 4096;

void record(App &state, const string &action, const Snapshot &snap) {
    if (static_cast<int>(state.undo.size()) >= MAX_HISTORY) {
        state.undo.erase(state.undo.begin());
    }
    state.undo.push_back(UndoEntry{action, snap});
}

bool can_undo(const App &state) {
    return !state.undo.empty();
}

string undo(App &state) {
    if (!can_undo(state)) {
        return "ERR UNDO";
    }
    UndoEntry entry = state.undo.back();
    state.undo.pop_back();
    restore(state, entry.snapshot);
    return "OK UNDO " + entry.action;
}
