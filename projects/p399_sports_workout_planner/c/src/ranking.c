#include "app.h"

int base_score(const Exercise *record) {
    int sets_count = record->sets;
    int reps = record->reps;
    int load = record->load;
    int duration = record->duration;
    if (strcmp(record->type, "STRENGTH") == 0) {
        return sets_count * reps * (load + 10) + duration * 15;
    }
    if (strcmp(record->type, "CARDIO") == 0) {
        return reps * (duration + load + 5) + sets_count * 20;
    }
    return sets_count * (duration + reps + 20) + load * 2;
}

int record_score(const Exercise *record) {
    return base_score(record) + record->sessions * 100;
}

static int compare_exercise(const Exercise *left, const Exercise *right) {
    int left_score = record_score(left);
    int right_score = record_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration > right->duration ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int ordered_records(State *state, Exercise *out[]) {
    for (int index = 0; index < state->count; index += 1) {
        out[index] = &state->exercises[index];
    }
    for (int index = 1; index < state->count; index += 1) {
        Exercise *key = out[index];
        int position = index - 1;
        while (position >= 0 && compare_exercise(out[position], key) > 0) {
            out[position + 1] = out[position];
            position -= 1;
        }
        out[position + 1] = key;
    }
    return state->count;
}

int top_records(State *state, int limit, Exercise *out[]) {
    Exercise *ordered[MAX_EXERCISES];
    int count = ordered_records(state, ordered);
    int selected = limit < count ? limit : count;
    for (int index = 0; index < selected; index += 1) {
        out[index] = ordered[index];
    }
    return selected;
}

Exercise *best_record(State *state) {
    Exercise *ordered[MAX_EXERCISES];
    int count = ordered_records(state, ordered);
    if (count == 0) {
        return NULL;
    }
    return ordered[0];
}
