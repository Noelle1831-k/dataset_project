#include "common.h"

int dom_field_index(const char *name) {
    if (name == NULL) return -1;
    if (strcmp(name, "mass") == 0) return FIELD_MASS;
    if (strcmp(name, "x") == 0) return FIELD_X;
    if (strcmp(name, "v") == 0) return FIELD_V;
    if (strcmp(name, "q") == 0) return FIELD_Q;
    return -1;
}

void dom_bounds(int field, i64 *low, i64 *high) {
    switch (field) {
    case FIELD_MASS: *low = 1; *high = 10000; break;
    case FIELD_X: *low = -1000000; *high = 1000000; break;
    case FIELD_V: *low = -100000; *high = 100000; break;
    case FIELD_Q: *low = -1000; *high = 1000; break;
    default: *low = 0; *high = -1; break;
    }
}

void dom_energy(const Body *body, i64 *out) {
    *out = body->mass * body->v * body->v / 1000;
}

StatusCode dom_make_body(const char *ident, i64 mass, i64 x, i64 v, i64 q, Body *out) {
    if (ident == NULL || *ident == '\0') return ST_BAD_ARG;
    i64 mass_low = 0, mass_high = 0, x_low = 0, x_high = 0;
    i64 v_low = 0, v_high = 0, q_low = 0, q_high = 0;
    dom_bounds(FIELD_MASS, &mass_low, &mass_high);
    dom_bounds(FIELD_X, &x_low, &x_high);
    dom_bounds(FIELD_V, &v_low, &v_high);
    dom_bounds(FIELD_Q, &q_low, &q_high);
    if (mass < mass_low || mass > mass_high || x < x_low || x > x_high ||
        v < v_low || v > v_high || q < q_low || q > q_high)
        return ST_BAD_ARG;
    strcpy(out->ident, ident);
    out->mass = mass;
    out->x = x;
    out->v = v;
    out->q = q;
    return ST_OK;
}

StatusCode dom_update(const Body *base, const i64 values[FIELD_COUNT],
                      const bool flags[FIELD_COUNT], Body *out) {
    bool any = false;
    for (int i = 0; i < FIELD_COUNT; i++) {
        if (flags[i]) any = true;
    }
    if (!any) return ST_BAD_ARG;
    *out = *base;
    for (int field = 0; field < FIELD_COUNT; field++) {
        if (!flags[field]) continue;
        i64 low = 0, high = 0;
        dom_bounds(field, &low, &high);
        if (values[field] < low || values[field] > high) return ST_BAD_ARG;
        if (field == FIELD_MASS) out->mass = values[field];
        if (field == FIELD_X) out->x = values[field];
        if (field == FIELD_V) out->v = values[field];
        if (field == FIELD_Q) out->q = values[field];
    }
    return ST_OK;
}

StatusCode dom_check_evolved(i64 x, i64 v) {
    i64 abs_v = v < 0 ? -v : v;
    i64 abs_x = x < 0 ? -x : x;
    if (abs_v > SAFE_V || abs_x > SAFE_X) return ST_RANGE;
    return ST_OK;
}
