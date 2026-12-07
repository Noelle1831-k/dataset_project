#include "common.h"

void srch_spec_init(FilterSpec *spec) {
    for (int i = 0; i < FIELD_COUNT; i++) {
        spec->has_min[i] = false;
        spec->has_max[i] = false;
        spec->min_value[i] = 0;
        spec->max_value[i] = 0;
    }
}

void srch_set_min(FilterSpec *spec, int field, i64 value) {
    spec->has_min[field] = true;
    spec->min_value[field] = value;
}

void srch_set_max(FilterSpec *spec, int field, i64 value) {
    spec->has_max[field] = true;
    spec->max_value[field] = value;
}

bool srch_passes(const Body *body, const FilterSpec *spec) {
    const i64 values[FIELD_COUNT] = {body->mass, body->x, body->v, body->q};
    for (int field = 0; field < FIELD_COUNT; field++) {
        if (spec->has_min[field] && values[field] < spec->min_value[field]) return false;
        if (spec->has_max[field] && values[field] > spec->max_value[field]) return false;
    }
    return true;
}

StatusCode srch_sort_key(const char *name, SortKey *out) {
    if (strcmp(name, "id") == 0) *out = SORT_ID;
    else if (strcmp(name, "mass") == 0) *out = SORT_MASS;
    else if (strcmp(name, "x") == 0) *out = SORT_X;
    else if (strcmp(name, "v") == 0) *out = SORT_V;
    else if (strcmp(name, "ke") == 0) *out = SORT_KE;
    else return ST_BAD_ARG;
    return ST_OK;
}

static i64 srch_criterion(const Body *body, SortKey key) {
    if (key == SORT_MASS) return body->mass;
    if (key == SORT_X) return body->x;
    if (key == SORT_V) return body->v;
    if (key == SORT_KE) {
        i64 energy = 0;
        dom_energy(body, &energy);
        return energy;
    }
    return 0;
}

static bool srch_before(const Body *left, const Body *right, SortKey key, bool descending) {
    int cmp = 0;
    if (key == SORT_ID) cmp = strcmp(left->ident, right->ident);
    else {
        i64 a = srch_criterion(left, key);
        i64 b = srch_criterion(right, key);
        cmp = a < b ? -1 : a > b ? 1 : 0;
    }
    return descending ? cmp > 0 : cmp < 0;
}

StatusCode srch_select(const Registry *reg, const FilterSpec *spec, SortKey key,
                       bool descending, int limit, Ranked *out) {
    out->matched = 0;
    out->visible_count = 0;
    for (int i = 0; i < reg->count; i++) {
        if (!srch_passes(&reg->items[i], spec)) continue;
        out->visible[out->visible_count++] = reg->items[i];
        out->matched++;
    }
    for (int i = 1; i < out->visible_count; i++) {
        Body held = out->visible[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out->visible[j].ident, held.ident) > 0) {
            out->visible[j + 1] = out->visible[j];
            j--;
        }
        out->visible[j + 1] = held;
    }
    for (int i = 1; i < out->visible_count; i++) {
        Body held = out->visible[i];
        int j = i - 1;
        while (j >= 0 && srch_before(&held, &out->visible[j], key, descending)) {
            out->visible[j + 1] = out->visible[j];
            j--;
        }
        out->visible[j + 1] = held;
    }
    if (limit < out->visible_count) out->visible_count = limit;
    return ST_OK;
}
