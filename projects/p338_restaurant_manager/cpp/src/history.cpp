#include "app.hpp"

void record(State &state, History &hist) {
    hist.snaps.push_back(snapshot(state));
    if (static_cast<int>(hist.snaps.size()) > MAX_HISTORY) {
        hist.snaps.erase(hist.snaps.begin());
    }
}

void drop(History &hist) {
    if (!hist.snaps.empty()) {
        hist.snaps.pop_back();
    }
}

int depth(const History &hist) {
    return static_cast<int>(hist.snaps.size());
}

std::string undo_steps(State &state, History &hist, int steps) {
    int done = 0;
    while (done < steps && !hist.snaps.empty()) {
        restore(state, hist.snaps.back());
        hist.snaps.pop_back();
        done += 1;
    }
    if (done == 0) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + std::to_string(done) + " " + std::to_string(state.tick);
}
