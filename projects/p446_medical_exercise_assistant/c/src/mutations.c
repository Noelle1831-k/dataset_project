#include "app.h"

MutationResult mutation_add(Store *store, const Exercise *exercise) {
    if (find_exercise(store, exercise->id) != NULL) {
        return MUT_EXISTS;
    }
    if (store->exercise_count >= MAX_EXERCISES) {
        return MUT_FULL;
    }
    history_capture(store, "ADD");
    store->exercises[store->exercise_count] = *exercise;
    store->exercise_count++;
    return MUT_OK;
}

MutationResult mutation_update(Store *store, int exercise_id, int difficulty,
                               int reps, int minutes) {
    Exercise *exercise = find_exercise(store, exercise_id);
    if (exercise == NULL) {
        return MUT_NOT_FOUND;
    }
    history_capture(store, "UPDATE");
    exercise->difficulty = difficulty;
    exercise->target_reps = reps;
    exercise->target_minutes = minutes;
    return MUT_OK;
}

MutationResult mutation_delete(Store *store, int exercise_id, int *removed) {
    int index = 0;
    if (find_exercise(store, exercise_id) == NULL) {
        return MUT_NOT_FOUND;
    }
    history_capture(store, "DELETE");
    *removed = 0;
    while (index < store->prescription_count) {
        if (store->prescriptions[index].exercise_id == exercise_id) {
            int move = index;
            while (move + 1 < store->prescription_count) {
                store->prescriptions[move] = store->prescriptions[move + 1];
                move++;
            }
            store->prescription_count--;
            (*removed)++;
        } else {
            index++;
        }
    }
    index = 0;
    while (index < store->exercise_count) {
        if (store->exercises[index].id == exercise_id) {
            int move = index;
            while (move + 1 < store->exercise_count) {
                store->exercises[move] = store->exercises[move + 1];
                move++;
            }
            store->exercise_count--;
            break;
        }
        index++;
    }
    return MUT_OK;
}

MutationResult mutation_prescribe(Store *store, const char *patient,
                                  int exercise_id, int weekly) {
    Prescription record;
    if (find_exercise(store, exercise_id) == NULL) {
        return MUT_NOT_FOUND;
    }
    if (find_prescription(store, patient, exercise_id) != NULL) {
        return MUT_DUPLICATE;
    }
    if (store->prescription_count >= MAX_PRESCRIPTIONS) {
        return MUT_FULL;
    }
    history_capture(store, "PRESCRIBE");
    memset(&record, 0, sizeof(Prescription));
    strncpy(record.patient, patient, WORD_SIZE - 1);
    record.exercise_id = exercise_id;
    record.weekly_target = weekly;
    store->prescriptions[store->prescription_count] = record;
    store->prescription_count++;
    return MUT_OK;
}

MutationResult mutation_log(Store *store, const char *patient, int exercise_id,
                            int reps, int minutes) {
    Prescription *record = find_prescription(store, patient, exercise_id);
    if (record == NULL) {
        return MUT_NOT_FOUND;
    }
    history_capture(store, "LOG");
    record->sessions++;
    record->total_reps += reps;
    record->total_minutes += minutes;
    return MUT_OK;
}
