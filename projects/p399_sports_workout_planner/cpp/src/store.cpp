#include "app.hpp"

using namespace std;

State blankState() {
    State state;
    return state;
}

Exercise createRecord(const string &exId, const string &kind, int setsCount,
                      int reps, int load, int duration) {
    Exercise record;
    record.id = exId;
    record.type = kind;
    record.sets = setsCount;
    record.reps = reps;
    record.load = load;
    record.duration = duration;
    record.sessions = 0;
    record.totalReps = 0;
    record.rpeMax = 0;
    return record;
}

Exercise *lookupExercise(State &state, const string &exId) {
    for (int index = 0; index < state.count; index += 1) {
        if (state.exercises[index].id == exId) {
            return &state.exercises[index];
        }
    }
    return nullptr;
}

const Exercise *lookupExercise(const State &state, const string &exId) {
    for (int index = 0; index < state.count; index += 1) {
        if (state.exercises[index].id == exId) {
            return &state.exercises[index];
        }
    }
    return nullptr;
}

bool insertExercise(State &state, const Exercise &record) {
    if (state.count >= 500) {
        return false;
    }
    state.exercises[state.count] = record;
    state.count += 1;
    return true;
}

bool deleteExercise(State &state, const string &exId) {
    for (int index = 0; index < state.count; index += 1) {
        if (state.exercises[index].id == exId) {
            for (int move = index; move + 1 < state.count; move += 1) {
                state.exercises[move] = state.exercises[move + 1];
            }
            state.count -= 1;
            return true;
        }
    }
    return false;
}

vector<int> sortedIndices(const State &state) {
    vector<int> indices;
    for (int index = 0; index < state.count; index += 1) {
        indices.push_back(index);
    }
    sort(indices.begin(), indices.end(), [&state](int left, int right) {
        return state.exercises[left].id < state.exercises[right].id;
    });
    return indices;
}

void restoreExercise(Exercise &target, const Exercise &snapshot) {
    target.type = snapshot.type;
    target.sets = snapshot.sets;
    target.reps = snapshot.reps;
    target.load = snapshot.load;
    target.duration = snapshot.duration;
    target.sessions = snapshot.sessions;
    target.totalReps = snapshot.totalReps;
    target.rpeMax = snapshot.rpeMax;
}
