#include "app.hpp"

void History::reset() {
    frames.clear();
}

void History::trim() {
    while (frames.size() >= 64) {
        frames.erase(frames.begin());
    }
}

void History::push(const Store &store) {
    trim();
    Snapshot snap;
    snap.roster = store.roster;
    snap.party = store.party;
    frames.push_back(snap);
}

bool History::undo(Store &store) {
    if (frames.empty()) {
        return false;
    }
    Snapshot snap = frames.back();
    frames.pop_back();
    store.roster = snap.roster;
    store.party = snap.party;
    return true;
}
