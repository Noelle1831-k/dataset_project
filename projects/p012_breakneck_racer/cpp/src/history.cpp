#include "app.hpp"

static const std::size_t STACK_LIMIT = 64;

Snapshot take_snapshot(const Store &store) {
    Snapshot snap;
    snap.capacity = store.capacity;
    snap.cars = store.cars;
    snap.tracks = store.tracks;
    snap.races = store.races;
    return snap;
}

void apply_snapshot(Store &store, const Snapshot &snap) {
    store.capacity = snap.capacity;
    store.cars = snap.cars;
    store.tracks = snap.tracks;
    store.races = snap.races;
}

History::History() {
}

void History::clear() {
    stack.clear();
}

void History::push(const Snapshot &snap) {
    if (stack.size() >= STACK_LIMIT) {
        stack.erase(stack.begin());
    }
    stack.push_back(snap);
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

int History::undo(Store &store, int want) {
    int done = 0;
    while (done < want && !stack.empty()) {
        Snapshot snap = stack.back();
        stack.pop_back();
        apply_snapshot(store, snap);
        done += 1;
    }
    return done;
}
