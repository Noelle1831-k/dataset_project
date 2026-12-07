#include "app.hpp"

using namespace std;

void recordAction(State &state, const string &kind, const string &exId,
                  const Exercise *snapshot) {
    if (state.historyCount >= 1000) {
        for (int index = 0; index + 1 < state.historyCount; index += 1) {
            state.history[index] = state.history[index + 1];
        }
        state.historyCount -= 1;
    }
    Action &action = state.history[state.historyCount];
    action.kind = kind;
    action.id = exId;
    action.hasSnap = snapshot != nullptr;
    if (snapshot != nullptr) {
        action.snap = *snapshot;
    }
    state.historyCount += 1;
}

bool undoAction(State &state, string &kind, string &exId) {
    if (state.historyCount <= 0) {
        return false;
    }
    state.historyCount -= 1;
    Action action = state.history[state.historyCount];
    kind = action.kind;
    exId = action.id;
    if (action.kind == "ADD") {
        deleteExercise(state, action.id);
        return true;
    }
    if (action.kind == "REMOVE") {
        if (action.hasSnap && state.count < 500) {
            state.exercises[state.count] = action.snap;
            state.count += 1;
        }
        return true;
    }
    Exercise *target = lookupExercise(state, action.id);
    if (target != nullptr && action.hasSnap) {
        restoreExercise(*target, action.snap);
    }
    return true;
}
