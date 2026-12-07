#include "app.hpp"

using namespace std;

Store::Store() : bpm(120), shift(0) {
}

int indexOf(const Store &store, const string &stepId) {
    for (size_t index = 0; index < store.steps.size(); index += 1) {
        if (store.steps[index].id == stepId) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool hasId(const Store &store, const string &stepId) {
    return indexOf(store, stepId) >= 0;
}

Step *getStep(Store &store, const string &stepId) {
    int index = indexOf(store, stepId);
    if (index < 0) {
        return nullptr;
    }
    return &store.steps[static_cast<size_t>(index)];
}

Snapshot snapshot(const Store &store) {
    Snapshot snap;
    snap.bpm = store.bpm;
    snap.shift = store.shift;
    snap.steps = store.steps;
    return snap;
}

void restore(Store &store, const Snapshot &snap) {
    store.bpm = snap.bpm;
    store.shift = snap.shift;
    store.steps = snap.steps;
}

int beatsTotal(const Store &store) {
    int total = 0;
    for (const Step &step : store.steps) {
        total += step.beats;
    }
    return total;
}
