#include "app.h"

int store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->history = (Snapshot *)calloc(MAX_HISTORY, sizeof(Snapshot));
    if (store->history == NULL) {
        return 0;
    }
    store->history_start = 0;
    store->history_count = 0;
    return 1;
}

Exercise *find_exercise(Store *store, int exercise_id) {
    int index = 0;
    while (index < store->exercise_count) {
        if (store->exercises[index].id == exercise_id) {
            return &store->exercises[index];
        }
        index++;
    }
    return NULL;
}

Prescription *find_prescription(Store *store, const char *patient, int exercise_id) {
    int index = 0;
    while (index < store->prescription_count) {
        Prescription *record = &store->prescriptions[index];
        if (record->exercise_id == exercise_id &&
            strcmp(record->patient, patient) == 0) {
            return record;
        }
        index++;
    }
    return NULL;
}

int remove_prescription(Store *store, const char *patient, int exercise_id) {
    int index = 0;
    while (index < store->prescription_count) {
        Prescription *record = &store->prescriptions[index];
        if (record->exercise_id == exercise_id &&
            strcmp(record->patient, patient) == 0) {
            int move = index;
            while (move + 1 < store->prescription_count) {
                store->prescriptions[move] = store->prescriptions[move + 1];
                move++;
            }
            store->prescription_count--;
            return 1;
        }
        index++;
    }
    return 0;
}

int patient_exists(Store *store, const char *patient) {
    int index = 0;
    while (index < store->prescription_count) {
        if (strcmp(store->prescriptions[index].patient, patient) == 0) {
            return 1;
        }
        index++;
    }
    return 0;
}

int patient_count(Store *store) {
    int names = 0;
    int index = 0;
    while (index < store->prescription_count) {
        const char *patient = store->prescriptions[index].patient;
        int found = 0;
        int scan = 0;
        while (scan < index) {
            if (strcmp(store->prescriptions[scan].patient, patient) == 0) {
                found = 1;
                break;
            }
            scan++;
        }
        if (!found) {
            names++;
        }
        index++;
    }
    return names;
}

int session_count(Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->prescription_count) {
        total += store->prescriptions[index].sessions;
        index++;
    }
    return total;
}
