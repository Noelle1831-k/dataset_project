#include "app.hpp"

using namespace std;

static const int HISTORY_LIMIT = 64;

void history_reset(History &history) {
    history.snapshots.clear();
}

int history_size(const History &history) {
    return (int)history.snapshots.size();
}

void history_record(History &history, const GameState &state) {
    history.snapshots.push_back(state);
    if ((int)history.snapshots.size() > HISTORY_LIMIT) {
        history.snapshots.erase(history.snapshots.begin());
    }
}

bool history_undo(History &history, int steps, GameState &restored) {
    if (steps < 1 || steps > (int)history.snapshots.size()) {
        return false;
    }
    int count = 0;
    while (count < steps) {
        restored = history.snapshots.back();
        history.snapshots.pop_back();
        count += 1;
    }
    return true;
}
