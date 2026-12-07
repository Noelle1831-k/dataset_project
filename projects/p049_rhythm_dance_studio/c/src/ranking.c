#include "app.h"

static int class_before(const ClassRecord *left, const ClassRecord *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions;
    }
    return strcmp(left->id, right->id) < 0;
}

static int instructor_before(const Instructor *left, const Instructor *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_classes(ClassRecord *rows[], int count) {
    for (int index = 1; index < count; index += 1) {
        ClassRecord *key = rows[index];
        int position = index - 1;
        while (position >= 0 && !class_before(rows[position], key)) {
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
}

static void sort_instructors(Instructor *rows[], int count) {
    for (int index = 1; index < count; index += 1) {
        Instructor *key = rows[index];
        int position = index - 1;
        while (position >= 0 && !instructor_before(rows[position], key)) {
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
}

void top_classes(State *state, int limit) {
    ClassRecord *rows[MAX_CLASSES];
    int total = 0;
    for (int index = 0; index < state->class_count; index += 1) {
        rows[total] = &state->classes[index];
        total += 1;
    }
    sort_classes(rows, total);
    int chosen = limit < total ? limit : total;
    printf("TOP CLASSES count=%d\n", chosen);
    for (int index = 0; index < chosen; index += 1) {
        ClassRecord *record = rows[index];
        printf("CLASS_RANK %d %s revenue=%d sessions=%d booked=%d\n",
               index + 1, record->id, record->revenue, record->sessions,
               booked_count(record));
    }
}

void top_instructors(State *state, int limit) {
    Instructor *rows[MAX_INSTRUCTORS];
    int total = 0;
    for (int index = 0; index < state->instructor_count; index += 1) {
        rows[total] = &state->instructors[index];
        total += 1;
    }
    sort_instructors(rows, total);
    int chosen = limit < total ? limit : total;
    printf("TOP INSTRUCTORS count=%d\n", chosen);
    for (int index = 0; index < chosen; index += 1) {
        Instructor *record = rows[index];
        printf("INSTRUCTOR_RANK %d %s revenue=%d sessions=%d skill=%d\n",
               index + 1, record->id, record->revenue, record->sessions,
               record->skill);
    }
}
