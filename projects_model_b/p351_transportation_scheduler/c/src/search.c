#include "common.h"

static int trip_order(const void *left_ptr, const void *right_ptr) {
    const Trip *left = (const Trip *)left_ptr;
    const Trip *right = (const Trip *)right_ptr;
    if (left->duration_min != right->duration_min) {
        return left->duration_min < right->duration_min ? -1 : 1;
    }
    if (left->cost_cents != right->cost_cents) {
        return left->cost_cents < right->cost_cents ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

bool srch_filter(const Registry *reg, const FilterSpec *spec, TripVec *out) {
    int i;
    vec_init(out);
    for (i = 0; i < reg->len; ++i) {
        const Trip *trip = &reg->items[i];
        if (spec->has_mode && strcmp(trip->mode, spec->mode) != 0) {
            continue;
        }
        if (spec->has_origin && strcmp(trip->origin, spec->origin) != 0) {
            continue;
        }
        if (spec->has_destination && strcmp(trip->destination, spec->destination) != 0) {
            continue;
        }
        if (spec->has_max_duration && trip->duration_min > spec->max_duration) {
            continue;
        }
        if (spec->has_max_cost && trip->cost_cents > spec->max_cost) {
            continue;
        }
        if (!vec_push(out, trip)) {
            vec_free(out);
            return false;
        }
    }
    qsort(out->items, (size_t)out->len, sizeof(Trip), trip_order);
    return true;
}

StatusCode srch_plan(const Registry *reg, const char *origin, const char *destination,
                     int64_t max_duration, int64_t budget, Trip *out, int64_t *score) {
    int i;
    bool found = false;
    int64_t best_score = 0;
    const Trip *best = NULL;
    for (i = 0; i < reg->len; ++i) {
        const Trip *trip = &reg->items[i];
        int64_t value;
        if (strcmp(trip->origin, origin) != 0 || strcmp(trip->destination, destination) != 0) {
            continue;
        }
        if (trip->duration_min > max_duration || trip->cost_cents > budget) {
            continue;
        }
        value = dom_score(trip);
        if (!found || value < best_score
            || (value == best_score && strcmp(trip->id, best->id) < 0)) {
            found = true;
            best_score = value;
            best = trip;
        }
    }
    if (!found) {
        return ST_EMPTY;
    }
    *out = *best;
    *score = best_score;
    return ST_OK;
}
