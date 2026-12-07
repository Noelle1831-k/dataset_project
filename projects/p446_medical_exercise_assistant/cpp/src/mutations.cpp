#include "app.hpp"

using namespace std;

string add_exercise(Store& store, const Exercise& exercise) {
    if (find_exercise(store, exercise.id) != nullptr) {
        return "ERR EXISTS";
    }
    history_capture(store, "ADD");
    store.exercises.push_back(exercise);
    return "OK ADD " + to_string(exercise.id);
}

string update_exercise(Store& store, int exercise_id, int difficulty, int reps, int minutes) {
    Exercise* exercise = find_exercise(store, exercise_id);
    if (exercise == nullptr) {
        return "ERR NOT_FOUND";
    }
    history_capture(store, "UPDATE");
    exercise->difficulty = difficulty;
    exercise->target_reps = reps;
    exercise->target_minutes = minutes;
    return "OK UPDATE " + to_string(exercise_id);
}

string delete_exercise(Store& store, int exercise_id) {
    if (find_exercise(store, exercise_id) == nullptr) {
        return "ERR NOT_FOUND";
    }
    history_capture(store, "DELETE");
    int removed = 0;
    size_t index = 0;
    while (index < store.prescriptions.size()) {
        if (store.prescriptions[index].exercise_id == exercise_id) {
            store.prescriptions.erase(store.prescriptions.begin() + static_cast<long>(index));
            removed += 1;
        } else {
            index += 1;
        }
    }
    for (size_t i = 0; i < store.exercises.size(); ++i) {
        if (store.exercises[i].id == exercise_id) {
            store.exercises.erase(store.exercises.begin() + static_cast<long>(i));
            break;
        }
    }
    return "OK DELETE " + to_string(exercise_id) + " " + to_string(removed);
}

string prescribe(Store& store, const string& patient, int exercise_id, int weekly) {
    if (find_exercise(store, exercise_id) == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (find_prescription(store, patient, exercise_id) != nullptr) {
        return "ERR DUPLICATE";
    }
    history_capture(store, "PRESCRIBE");
    Prescription record;
    record.patient = patient;
    record.exercise_id = exercise_id;
    record.weekly_target = weekly;
    record.sessions = 0;
    record.total_reps = 0;
    record.total_minutes = 0;
    store.prescriptions.push_back(record);
    return "OK PRESCRIBE " + patient + " " + to_string(exercise_id);
}

string log_session(Store& store, const string& patient, int exercise_id, int reps, int minutes) {
    Prescription* record = find_prescription(store, patient, exercise_id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    history_capture(store, "LOG");
    record->sessions += 1;
    record->total_reps += reps;
    record->total_minutes += minutes;
    return "OK LOG " + patient + " " + to_string(exercise_id);
}
