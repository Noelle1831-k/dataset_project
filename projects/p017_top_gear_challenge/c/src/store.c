#include "app.h"

void store_init(State *state, int track_len, int time_limit, int fuel_cap) {
    memset(state, 0, sizeof(State));
    state->initialized = 1;
    state->track_len = track_len;
    state->time_limit = time_limit;
    state->fuel_cap = fuel_cap;
}

int store_find_index(const State *state, const char *cid) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->cars[index].cid, cid) == 0) {
            return index;
        }
    }
    return -1;
}

Car *store_find(State *state, const char *cid) {
    int index = store_find_index(state, cid);
    if (index < 0) {
        return NULL;
    }
    return &state->cars[index];
}

int store_add(State *state, const char *cid, int speed, int eff) {
    if (state->count >= MAX_CARS) {
        return 0;
    }
    Car *car = &state->cars[state->count];
    memset(car, 0, sizeof(Car));
    strncpy(car->cid, cid, sizeof(car->cid) - 1);
    car->speed = speed;
    car->eff = eff;
    car->fuel = state->fuel_cap;
    state->count += 1;
    return 1;
}

void store_remove(State *state, int index) {
    for (int pos = index; pos + 1 < state->count; pos += 1) {
        state->cars[pos] = state->cars[pos + 1];
    }
    state->count -= 1;
}
