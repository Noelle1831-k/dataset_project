#include "app.h"

void store_new_state(RaceState *state) {
    state->capacity = 0;
    state->initialized = false;
    state->elapsed = 0;
    state->racer_count = 0;
    memset(state->racers, 0, sizeof(state->racers));
}

void store_reset_state(RaceState *state, int capacity) {
    state->capacity = capacity;
    state->initialized = true;
    state->elapsed = 0;
    state->racer_count = 0;
    memset(state->racers, 0, sizeof(state->racers));
}

Racer *store_find_racer(RaceState *state, int rid) {
    for (int index = 0; index < state->racer_count; index += 1) {
        if (state->racers[index].rid == rid) {
            return &state->racers[index];
        }
    }
    return NULL;
}

const char *store_can_add(RaceState *state, int rid) {
    if (!state->initialized) {
        return "STATE";
    }
    if (state->racer_count >= state->capacity) {
        return "FULL";
    }
    if (store_find_racer(state, rid) != NULL) {
        return "DUP";
    }
    return NULL;
}

void store_add_racer(RaceState *state, const Racer *racer) {
    if (state->racer_count < MAX_CAPACITY) {
        state->racers[state->racer_count] = *racer;
        state->racer_count += 1;
    }
}

int store_remove_racer(RaceState *state, int rid) {
    for (int index = 0; index < state->racer_count; index += 1) {
        if (state->racers[index].rid == rid) {
            for (int move = index; move + 1 < state->racer_count; move += 1) {
                state->racers[move] = state->racers[move + 1];
            }
            state->racer_count -= 1;
            return 1;
        }
    }
    return 0;
}

void store_copy_state(RaceState *target, const RaceState *source) {
    *target = *source;
}

void store_restore_state(RaceState *state, const RaceState *snapshot) {
    *state = *snapshot;
}
