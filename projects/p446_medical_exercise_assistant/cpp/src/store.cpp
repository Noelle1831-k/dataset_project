#include "app.hpp"

using namespace std;

Exercise* find_exercise(Store& store, int exercise_id) {
    for (size_t i = 0; i < store.exercises.size(); ++i) {
        if (store.exercises[i].id == exercise_id) {
            return &store.exercises[i];
        }
    }
    return nullptr;
}

Prescription* find_prescription(Store& store, const string& patient, int exercise_id) {
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        Prescription& record = store.prescriptions[i];
        if (record.patient == patient && record.exercise_id == exercise_id) {
            return &record;
        }
    }
    return nullptr;
}

bool remove_prescription(Store& store, const string& patient, int exercise_id) {
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        Prescription& record = store.prescriptions[i];
        if (record.patient == patient && record.exercise_id == exercise_id) {
            store.prescriptions.erase(store.prescriptions.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool patient_exists(Store& store, const string& patient) {
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        if (store.prescriptions[i].patient == patient) {
            return true;
        }
    }
    return false;
}

int patient_count(Store& store) {
    vector<string> names;
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        const string& patient = store.prescriptions[i].patient;
        if (find(names.begin(), names.end(), patient) == names.end()) {
            names.push_back(patient);
        }
    }
    return static_cast<int>(names.size());
}

int session_count(Store& store) {
    int total = 0;
    for (size_t i = 0; i < store.prescriptions.size(); ++i) {
        total += store.prescriptions[i].sessions;
    }
    return total;
}
