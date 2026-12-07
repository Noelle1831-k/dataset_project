#include "app.hpp"

using namespace std;

void history_clear(History &history) {
    history.snapshots.clear();
}

void history_record(History &history, const State &state) {
    if (static_cast<int>(history.snapshots.size()) >= MAX_HISTORY) {
        history.snapshots.erase(history.snapshots.begin());
    }
    history.snapshots.push_back(state);
}

int history_depth(const History &history) {
    return static_cast<int>(history.snapshots.size());
}

bool history_restore(History &history, State &state, int steps) {
    if (steps < 1 || steps > static_cast<int>(history.snapshots.size())) {
        return false;
    }
    for (int count = 0; count < steps; count += 1) {
        state = history.snapshots.back();
        history.snapshots.pop_back();
    }
    return true;
}
