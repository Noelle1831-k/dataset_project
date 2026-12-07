#include "app.h"

void init_state(State *state) {
    memset(state, 0, sizeof(State));
    state->initialized = 0;
    state->wind = 0;
    state->visibility = 100;
    state->ammo = 10;
    state->alert = 0;
    state->score = 0;
    state->shots = 0;
    state->hits = 0;
    state->failed = 0;
    state->target_count = 0;
}

void reset_state(State *state) {
    init_state(state);
}

int find_target(const State *state, const char *target_id) {
    int index = 0;
    while (index < state->target_count) {
        if (strcmp(state->targets[index].id, target_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int add_target(State *state, const char *target_id, int priority,
               int distance, int value) {
    if (state->target_count >= MAX_TARGETS) {
        return -1;
    }
    int index = state->target_count;
    Target *target = &state->targets[index];
    snprintf(target->id, sizeof(target->id), "%s", target_id);
    target->priority = priority;
    target->distance = distance;
    target->value = value;
    target->status = ACTIVE;
    state->target_count += 1;
    return index;
}

int active_count(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->target_count) {
        if (state->targets[index].status == ACTIVE) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

int neutralized_count(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->target_count) {
        if (state->targets[index].status == NEUTRALIZED) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

int value_total(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->target_count) {
        total += state->targets[index].value;
        index += 1;
    }
    return total;
}

int active_value(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->target_count) {
        if (state->targets[index].status == ACTIVE) {
            total += state->targets[index].value;
        }
        index += 1;
    }
    return total;
}
