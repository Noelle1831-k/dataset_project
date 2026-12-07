#include "app.h"

State new_state(void) {
    State state;
    memset(&state, 0, sizeof(state));
    return state;
}

State init_state(int capacity, int food) {
    State state = new_state();
    state.initialized = 1;
    state.capacity = capacity;
    state.food = food;
    return state;
}

int find_index(const State *state, const char *animal_id) {
    for (int i = 0; i < state->count; i += 1) {
        if (strcmp(state->animals[i].id, animal_id) == 0) {
            return i;
        }
    }
    return -1;
}

Animal *find_animal(State *state, const char *animal_id) {
    int index = find_index(state, animal_id);
    if (index < 0) {
        return NULL;
    }
    return &state->animals[index];
}

int add_animal(State *state, const Animal *animal) {
    if (state->count >= state->capacity) {
        return 0;
    }
    state->animals[state->count] = *animal;
    state->count += 1;
    return 1;
}

int remove_animal(State *state, int index, Animal *removed) {
    if (index < 0 || index >= state->count) {
        return 0;
    }
    *removed = state->animals[index];
    for (int i = index; i < state->count - 1; i += 1) {
        state->animals[i] = state->animals[i + 1];
    }
    state->count -= 1;
    return 1;
}

Snapshot snapshot(const State *state) {
    Snapshot record;
    memset(&record, 0, sizeof(record));
    record.count = state->count;
    for (int i = 0; i < state->count; i += 1) {
        record.animals[i] = state->animals[i];
    }
    record.food = state->food;
    record.released = state->released;
    record.steps = state->steps;
    return record;
}

void restore(State *state, const Snapshot *record) {
    state->count = record->count;
    for (int i = 0; i < record->count; i += 1) {
        state->animals[i] = record->animals[i];
    }
    state->food = record->food;
    state->released = record->released;
    state->steps = record->steps;
}

int count_animals(const State *state) {
    return state->count;
}
