#include "app.h"

bool field_bounds(const char *field, int *low, int *high) {
    if (strcmp(field, "speed") == 0) {
        *low = 50;
        *high = 400;
        return true;
    }
    if (strcmp(field, "grip") == 0) {
        *low = 10;
        *high = 100;
        return true;
    }
    if (strcmp(field, "reliability") == 0) {
        *low = 1;
        *high = 100;
        return true;
    }
    return false;
}

const char *add_car(State *state, const char *cid, const char *name,
                    int speed, int grip, int rel) {
    if (state->car_count >= MAX_CARS) {
        return "FULL";
    }
    if (find_car(state, cid) != NULL) {
        return "DUP_ID";
    }
    Car *car = &state->cars[state->car_count];
    copy_text(car->id, ID_LIMIT + 1, cid);
    copy_text(car->name, NAME_LIMIT + 1, name);
    car->speed = speed;
    car->grip = grip;
    car->reliability = rel;
    state->car_count += 1;
    return NULL;
}

const char *update_car(State *state, const char *cid, const char *field, int value) {
    Car *car = find_car(state, cid);
    if (car == NULL) {
        return "NOT_FOUND";
    }
    int low = 0;
    int high = 0;
    if (!field_bounds(field, &low, &high)) {
        return "BAD_FIELD";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    if (strcmp(field, "speed") == 0) {
        car->speed = value;
    } else if (strcmp(field, "grip") == 0) {
        car->grip = value;
    } else {
        car->reliability = value;
    }
    return NULL;
}

const char *delete_car(State *state, const char *cid) {
    int idx = car_index(state, cid);
    if (idx < 0) {
        return "NOT_FOUND";
    }
    int i = idx;
    while (i + 1 < state->car_count) {
        state->cars[i] = state->cars[i + 1];
        i += 1;
    }
    state->car_count -= 1;
    return NULL;
}

int race_time(const char *track, const Car *car) {
    TrackProfile prof = track_profile(track);
    int straight = (prof.length_m * 3600) / car->speed;
    int turn = (prof.turns * 12000) / car->grip;
    int lap = ((straight + turn) * prof.surface_bp) / 1000;
    int risk = (int)((fold_code(track) * 7u + fold_code(car->id)) % 100u);
    int penalty = 0;
    if (risk >= car->reliability) {
        penalty = 1500 + (risk % 7) * 250;
    }
    return lap * prof.laps + penalty;
}

bool record_race(State *state, const char *track, const Car *car, int *total) {
    if (state->result_count >= MAX_RESULTS) {
        return false;
    }
    *total = race_time(track, car);
    state->seq += 1;
    RaceResult *res = &state->results[state->result_count];
    copy_text(res->track, TRACK_LIMIT + 1, track);
    copy_text(res->car, ID_LIMIT + 1, car->id);
    res->ms = *total;
    res->seq = state->seq;
    state->result_count += 1;
    return true;
}
