#include "app.hpp"

using namespace std;

int average_score(Store& store) {
    long long total = 0;
    int count = 0;
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        Prescription& record = store.prescriptions[i];
        Exercise* exercise = find_exercise(store, record.exercise_id);
        if (exercise == nullptr) {
            continue;
        }
        int completion = 0;
        int form = 0;
        int duration = 0;
        int score = 0;
        ranking_metrics(record, *exercise, completion, form, duration, score);
        total += score;
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    return static_cast<int>(total / count);
}

string stats_line(Store& store) {
    string line = "STATS ex=" + to_string(store.exercises.size()) +
        " patients=" + to_string(patient_count(store)) +
        " prescriptions=" + to_string(prescription_count(store)) +
        " sessions=" + to_string(session_count(store)) +
        " avg=" + to_string(average_score(store));
    return line;
}
