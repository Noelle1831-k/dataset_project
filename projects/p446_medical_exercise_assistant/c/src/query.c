#include "app.h"

static int compare_exercises(const void *left, const void *right) {
    Exercise *a = *(Exercise * const *)left;
    Exercise *b = *(Exercise * const *)right;
    int names = strcmp(a->name, b->name);
    if (names != 0) {
        return names;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void query_print_list(Store *store, const char *condition) {
    Exercise *selected[MAX_EXERCISES];
    int count = 0;
    int index = 0;
    while (index < store->exercise_count) {
        Exercise *exercise = &store->exercises[index];
        if (condition == NULL || strcmp(exercise->condition, condition) == 0) {
            selected[count] = exercise;
            count++;
        }
        index++;
    }
    qsort(selected, (size_t)count, sizeof(Exercise *), compare_exercises);
    index = 0;
    while (index < count) {
        Exercise *exercise = selected[index];
        printf("EX %d %s %s %d %d %d\n", exercise->id, exercise->name,
               exercise->condition, exercise->difficulty,
               exercise->target_reps, exercise->target_minutes);
        index++;
    }
}

int query_prescription_count(Store *store) {
    return store->prescription_count;
}

int query_patient_exists(Store *store, const char *patient) {
    return patient_exists(store, patient);
}
