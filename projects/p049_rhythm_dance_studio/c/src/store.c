#include "app.h"

void state_init(State *state, int cash) {
    memset(state, 0, sizeof(State));
    state->cash = cash;
    state->payroll = 0;
}

Instructor *find_instructor(State *state, const char *id) {
    for (int index = 0; index < state->instructor_count; index += 1) {
        if (strcmp(state->instructors[index].id, id) == 0) {
            return &state->instructors[index];
        }
    }
    return NULL;
}

ClassRecord *find_class(State *state, const char *id) {
    for (int index = 0; index < state->class_count; index += 1) {
        if (strcmp(state->classes[index].id, id) == 0) {
            return &state->classes[index];
        }
    }
    return NULL;
}

Instructor *add_instructor(State *state, const char *id, const char *name, int skill, int rate) {
    if (state->instructor_count >= MAX_INSTRUCTORS) {
        return NULL;
    }
    Instructor *record = &state->instructors[state->instructor_count];
    memset(record, 0, sizeof(Instructor));
    snprintf(record->id, sizeof(record->id), "%s", id);
    snprintf(record->name, sizeof(record->name), "%s", name);
    record->skill = skill;
    record->rate = rate;
    state->instructor_count += 1;
    return record;
}

ClassRecord *add_class(State *state, const char *id, const char *title,
                       const char *instructor_id, int price, int capacity) {
    if (state->class_count >= MAX_CLASSES) {
        return NULL;
    }
    ClassRecord *record = &state->classes[state->class_count];
    memset(record, 0, sizeof(ClassRecord));
    snprintf(record->id, sizeof(record->id), "%s", id);
    snprintf(record->title, sizeof(record->title), "%s", title);
    snprintf(record->instructor_id, sizeof(record->instructor_id), "%s", instructor_id);
    record->price = price;
    record->capacity = capacity;
    state->class_count += 1;
    return record;
}

int booked_count(const ClassRecord *record) {
    return record->booking_count;
}
