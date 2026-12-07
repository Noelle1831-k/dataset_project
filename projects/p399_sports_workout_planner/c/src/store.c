#include "app.h"

void blank_state(State *state) {
    memset(state, 0, sizeof(*state));
    state->ready = 0;
    state->count = 0;
    state->history_count = 0;
}

Exercise create_record(const char *ex_id, const char *kind, int sets_count,
                       int reps, int load, int duration) {
    Exercise record;
    memset(&record, 0, sizeof(record));
    copy_text(record.id, ID_MAX, ex_id);
    copy_text(record.type, KIND_MAX, kind);
    record.sets = sets_count;
    record.reps = reps;
    record.load = load;
    record.duration = duration;
    record.sessions = 0;
    record.total_reps = 0;
    record.rpe_max = 0;
    return record;
}

Exercise *lookup_exercise(State *state, const char *ex_id) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->exercises[index].id, ex_id) == 0) {
            return &state->exercises[index];
        }
    }
    return NULL;
}

int insert_exercise(State *state, const Exercise *record) {
    if (state->count >= MAX_EXERCISES) {
        return 0;
    }
    state->exercises[state->count] = *record;
    state->count += 1;
    return 1;
}

int delete_exercise(State *state, const char *ex_id) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->exercises[index].id, ex_id) == 0) {
            for (int move = index; move + 1 < state->count; move += 1) {
                state->exercises[move] = state->exercises[move + 1];
            }
            state->count -= 1;
            return 1;
        }
    }
    return 0;
}

int sorted_indices(const State *state, int indices[]) {
    for (int index = 0; index < state->count; index += 1) {
        indices[index] = index;
    }
    for (int index = 1; index < state->count; index += 1) {
        int key = indices[index];
        int position = index - 1;
        while (position >= 0 &&
               strcmp(state->exercises[indices[position]].id,
                      state->exercises[key].id) > 0) {
            indices[position + 1] = indices[position];
            position -= 1;
        }
        indices[position + 1] = key;
    }
    return state->count;
}

void restore_exercise(Exercise *target, const Exercise *snapshot) {
    target->type[0] = '\0';
    copy_text(target->type, KIND_MAX, snapshot->type);
    target->sets = snapshot->sets;
    target->reps = snapshot->reps;
    target->load = snapshot->load;
    target->duration = snapshot->duration;
    target->sessions = snapshot->sessions;
    target->total_reps = snapshot->total_reps;
    target->rpe_max = snapshot->rpe_max;
}
