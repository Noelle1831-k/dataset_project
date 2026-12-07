#include "app.h"

void state_reset(State *state, const char *name) {
    snprintf(state->name, ID_LEN, "%s", name);
    state->initialized = 0;
    state->car_count = 0;
    state->race_count = 0;
    state->weather = 0;
    for (int i = 0; i < 4; i += 1) {
        state->overrides[i] = -1;
    }
}

Car *state_find_car(State *state, const char *cid) {
    for (int i = 0; i < state->car_count; i += 1) {
        if (strcmp(state->cars[i].cid, cid) == 0) {
            return &state->cars[i];
        }
    }
    return NULL;
}

const Car *state_peek_car(const State *state, const char *cid) {
    for (int i = 0; i < state->car_count; i += 1) {
        if (strcmp(state->cars[i].cid, cid) == 0) {
            return &state->cars[i];
        }
    }
    return NULL;
}

int max_rid(const State *state) {
    int best = 0;
    for (int i = 0; i < state->race_count; i += 1) {
        if (state->races[i].rid > best) {
            best = state->races[i].rid;
        }
    }
    return best;
}

int races_for(const State *state, const char *cid) {
    int count = 0;
    for (int i = 0; i < state->race_count; i += 1) {
        if (strcmp(state->races[i].cid, cid) == 0) {
            count += 1;
        }
    }
    return count;
}
