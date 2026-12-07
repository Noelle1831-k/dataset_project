#include "app.hpp"

using namespace std;

int baseScore(const Exercise &record) {
    int setsCount = record.sets;
    int reps = record.reps;
    int load = record.load;
    int duration = record.duration;
    int value = 0;
    if (record.type == "STRENGTH") {
        value = setsCount * reps * (load + 10) + duration * 15;
    } else if (record.type == "CARDIO") {
        value = reps * (duration + load + 5) + setsCount * 20;
    } else {
        value = setsCount * (duration + reps + 20) + load * 2;
    }
    return value;
}

int recordScore(const Exercise &record) {
    return baseScore(record) + record.sessions * 100;
}

vector<const Exercise *> orderedRecords(const State &state) {
    vector<const Exercise *> records;
    for (int index = 0; index < state.count; index += 1) {
        records.push_back(&state.exercises[index]);
    }
    sort(records.begin(), records.end(), [](const Exercise *left,
                                            const Exercise *right) {
        int leftScore = recordScore(*left);
        int rightScore = recordScore(*right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        if (left->duration != right->duration) {
            return left->duration > right->duration;
        }
        return left->id < right->id;
    });
    return records;
}

vector<const Exercise *> topRecords(const State &state, int limit) {
    vector<const Exercise *> ordered = orderedRecords(state);
    int count = min(limit, static_cast<int>(ordered.size()));
    vector<const Exercise *> selected;
    for (int index = 0; index < count; index += 1) {
        selected.push_back(ordered[index]);
    }
    return selected;
}

const Exercise *bestRecord(const State &state) {
    vector<const Exercise *> ordered = orderedRecords(state);
    if (ordered.empty()) {
        return nullptr;
    }
    return ordered[0];
}
