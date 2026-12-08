#include "common.h"

Car *reg_find(RaceState *state, const char *cid) {
    int i;
    for (i = 0; i < state->count; ++i) {
        if (strcmp(state->cars[i].cid, cid) == 0) {
            return &state->cars[i];
        }
    }
    return NULL;
}

bool reg_has(RaceState *state, const char *cid) {
    return reg_find(state, cid) != NULL;
}

StatusCode reg_add(RaceState *state, const Car *car) {
    if (reg_has(state, car->cid)) {
        return ST_DUPLICATE;
    }
    if (state->count >= MAX_CARS) {
        return ST_BAD_ARG;
    }
    state->cars[state->count] = *car;
    state->count += 1;
    return ST_OK;
}

int reg_count(const RaceState *state) {
    return state->count;
}

int reg_active_count(const RaceState *state) {
    int i;
    int total = 0;
    for (i = 0; i < state->count; ++i) {
        if (state->cars[i].status == CAR_ACTIVE) {
            total += 1;
        }
    }
    return total;
}

int reg_finished_count(const RaceState *state) {
    return state->finish_count;
}

int64_t reg_total_score(const RaceState *state) {
    int i;
    int64_t total = 0;
    for (i = 0; i < state->count; ++i) {
        total += state->cars[i].score;
    }
    return total;
}

int reg_team_count(const RaceState *state, const char *team) {
    int i;
    int total = 0;
    for (i = 0; i < state->count; ++i) {
        if (strcmp(state->cars[i].team, team) == 0) {
            total += 1;
        }
    }
    return total;
}
