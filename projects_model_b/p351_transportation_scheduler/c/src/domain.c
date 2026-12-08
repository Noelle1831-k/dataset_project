#include "common.h"

static const char *MODES[4] = {"bus", "car", "rail", "walk"};

int dom_mode_index(const char *mode) {
    int i;
    for (i = 0; i < 4; ++i) {
        if (strcmp(mode, MODES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int64_t dom_penalty(const char *mode) {
    if (strcmp(mode, "bus") == 0) {
        return 0;
    }
    if (strcmp(mode, "rail") == 0) {
        return 50;
    }
    if (strcmp(mode, "car") == 0) {
        return 150;
    }
    return 400;
}

static bool copy_token(const Pair *pair, char *out, size_t cap, Err *err) {
    if (pair == NULL || !lex_token(pair->value, 32, out, cap, err)) {
        if (pair == NULL) {
            err_set(err, "ERR BAD_ARG");
        }
        return false;
    }
    return true;
}

bool dom_build(const Pairs *pairs, Trip *trip, Err *err) {
    const Pair *id = pairs_find(pairs, "id");
    const Pair *origin = pairs_find(pairs, "origin");
    const Pair *destination = pairs_find(pairs, "destination");
    const Pair *mode = pairs_find(pairs, "mode");
    const Pair *distance = pairs_find(pairs, "distance_m");
    const Pair *duration = pairs_find(pairs, "duration_min");
    const Pair *cost = pairs_find(pairs, "cost_cents");
    const Pair *seats = pairs_find(pairs, "seats");
    memset(trip, 0, sizeof(*trip));
    if (!copy_token(id, trip->id, sizeof(trip->id), err)
        || !copy_token(origin, trip->origin, sizeof(trip->origin), err)
        || !copy_token(destination, trip->destination, sizeof(trip->destination), err)) {
        return false;
    }
    if (mode == NULL || dom_mode_index(mode->value) < 0) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    snprintf(trip->mode, sizeof(trip->mode), "%s", mode->value);
    return lex_int(distance == NULL ? "" : distance->value, 0, 2000000, &trip->distance_m, err)
        && lex_int(duration == NULL ? "" : duration->value, 1, 10000, &trip->duration_min, err)
        && lex_int(cost == NULL ? "" : cost->value, 0, 10000000, &trip->cost_cents, err)
        && lex_int(seats == NULL ? "" : seats->value, 0, 1000, &trip->seats, err);
}

bool dom_apply(const Trip *trip, const Pairs *pairs, Trip *out, Err *err) {
    bool changed = false;
    int i;
    *out = *trip;
    for (i = 0; i < pairs->n; ++i) {
        const char *key = pairs->rows[i].key;
        const char *value = pairs->rows[i].value;
        if (strcmp(key, "id") == 0) {
            continue;
        }
        if (strcmp(key, "mode") == 0) {
            if (dom_mode_index(value) < 0) {
                err_set(err, "ERR BAD_ARG");
                return false;
            }
            snprintf(out->mode, sizeof(out->mode), "%s", value);
        } else if (strcmp(key, "duration_min") == 0) {
            if (!lex_int(value, 1, 10000, &out->duration_min, err)) {
                return false;
            }
        } else if (strcmp(key, "cost_cents") == 0) {
            if (!lex_int(value, 0, 10000000, &out->cost_cents, err)) {
                return false;
            }
        } else if (strcmp(key, "seats") == 0) {
            if (!lex_int(value, 0, 1000, &out->seats, err)) {
                return false;
            }
        } else {
            err_set(err, "ERR BAD_FIELD");
            return false;
        }
        changed = true;
    }
    if (!changed) {
        err_set(err, "ERR BAD_FIELD");
        return false;
    }
    return true;
}

int64_t dom_score(const Trip *trip) {
    return trip->duration_min * 100 + trip->cost_cents / 100 + dom_penalty(trip->mode);
}
