#include "app.hpp"

int push_history(Store &state, const Snapshot &snap) {
    if (static_cast<int>(state.hist.size()) >= MAX_HISTORY) {
        state.hist.erase(state.hist.begin());
    }
    state.hist.push_back(snap);
    return static_cast<int>(state.hist.size());
}

int history_depth(const Store &state) {
    return static_cast<int>(state.hist.size());
}

bool undo(Store &state, std::string &err) {
    if (state.hist.empty()) {
        err = "NO_UNDO";
        return false;
    }
    Snapshot snap = state.hist.back();
    state.hist.pop_back();
    restore(state, snap);
    err.clear();
    return true;
}

void clear_history(Store &state) {
    state.hist.clear();
}
