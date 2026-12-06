#include "app.hpp"

// Bounded snapshot stack used for multi-step rollback.

bool hist_push(Store &store, const std::string &label) {
    Snapshot snap;
    snap.label = label;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        Trip copy;
        clone_trip(store.trips[i], copy);
        snap.trips.push_back(copy);
    }
    if (static_cast<int>(store.stack.size()) >= MAX_TRIPS) {
        store.stack.erase(store.stack.begin());
    }
    store.stack.push_back(snap);
    return true;
}

std::string hist_undo(Store &store, int steps) {
    if (steps < 1) {
        return "UNDO";
    }
    if (steps > static_cast<int>(store.stack.size())) {
        return "UNDO";
    }
    Snapshot snap;
    for (int i = 0; i < steps; i += 1) {
        snap = store.stack.back();
        store.stack.pop_back();
    }
    store.trips.clear();
    for (size_t i = 0; i < snap.trips.size(); i += 1) {
        Trip copy;
        clone_trip(snap.trips[i], copy);
        store.trips.push_back(copy);
    }
    return "";
}
