#include "app.hpp"

namespace dungeon {

void history_push(State &state) {
    if (!state.has_hero) {
        return;
    }
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(clone_state(state));
}

int history_undo(State &state, int steps) {
    if (state.history.empty()) {
        return 0;
    }
    int actual = steps;
    if (actual > static_cast<int>(state.history.size())) {
        actual = static_cast<int>(state.history.size());
    }
    Snapshot target;
    int remaining = actual;
    while (remaining > 0) {
        target = state.history.back();
        state.history.pop_back();
        remaining--;
    }
    restore_state(state, target);
    return actual;
}

int history_depth(State &state) {
    return static_cast<int>(state.history.size());
}

}
