#include "app.hpp"

using namespace std;

void History::clear() {
    snaps.clear();
}

void History::push(const State &snapshot) {
    if (snaps.size() >= MAX_HISTORY) {
        snaps.erase(snaps.begin());
    }
    snaps.push_back(snapshot);
}

bool History::pop(State &out) {
    if (snaps.empty()) {
        return false;
    }
    out = snaps.back();
    snaps.pop_back();
    return true;
}

std::size_t History::depth() const {
    return snaps.size();
}

vector<string> undo(State &state, History &history, const vector<string> &toks) {
    if (toks.size() != 1) {
        throw Err("SYNTAX");
    }
    State snapshot;
    bool restored = history.pop(snapshot);
    if (!restored) {
        throw Err("UNDO_EMPTY");
    }
    state = snapshot;
    return {"OK UNDO " + to_string((long long)history.depth())};
}
