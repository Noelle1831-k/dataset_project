#include "app.h"

void copy_text(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

unsigned int fold_code(const char *text) {
    unsigned int acc = 0;
    size_t i = 0;
    while (text[i] != '\0') {
        acc = (acc * 31u + (unsigned int)text[i]) % (unsigned int)HASH_MOD;
        i += 1;
    }
    return acc;
}

void state_init(State *state) {
    state->car_count = 0;
    state->result_count = 0;
    state->seq = 0;
}

Car *find_car(State *state, const char *cid) {
    int i = 0;
    while (i < state->car_count) {
        if (strcmp(state->cars[i].id, cid) == 0) {
            return &state->cars[i];
        }
        i += 1;
    }
    return NULL;
}

int car_index(State *state, const char *cid) {
    int idx = 0;
    while (idx < state->car_count) {
        if (strcmp(state->cars[idx].id, cid) == 0) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

void clone_state(State *dst, const State *src) {
    dst->car_count = src->car_count;
    dst->result_count = src->result_count;
    dst->seq = src->seq;
    if (src->car_count > 0) {
        memcpy(dst->cars, src->cars, sizeof(Car) * (size_t)src->car_count);
    }
    if (src->result_count > 0) {
        memcpy(dst->results, src->results, sizeof(RaceResult) * (size_t)src->result_count);
    }
}

TrackProfile track_profile(const char *code) {
    unsigned int h = fold_code(code);
    TrackProfile prof;
    prof.laps = 2 + (int)(h % 3u);
    prof.length_m = 2000 + (int)((h / 3u) % 6u) * 500;
    prof.turns = 4 + (int)((h / 7u) % 5u);
    prof.surface_bp = 900 + (int)((h / 11u) % 101u);
    return prof;
}
