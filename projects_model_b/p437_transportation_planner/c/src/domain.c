#include "common.h"

static const char *kModes[MODE_COUNT] = {"BUS", "TRAIN", "CAR", "WALK", "BIKE"};

const char *dom_mode_name(int mode) {
    if (mode < 0 || mode >= MODE_COUNT) {
        return "BUS";
    }
    return kModes[mode];
}

int dom_mode_index(const char *name) {
    int index = 0;
    if (name == NULL) {
        return -1;
    }
    for (index = 0; index < MODE_COUNT; index += 1) {
        if (strcmp(kModes[index], name) == 0) {
            return index;
        }
    }
    return -1;
}

int64_t dom_efficiency(const Route *route) {
    int64_t denom = route->dur_min * INT64_C(1000) + route->cost_cents * INT64_C(10) + 1;
    int64_t raw = (route->dist_m * INT64_C(10000)) / denom;
    if (raw > INT64_C(10000)) {
        return INT64_C(10000);
    }
    return raw;
}

int dom_invariant(const Route *route) {
    if (route->mode < 0 || route->mode >= MODE_COUNT) {
        return 0;
    }
    if (route->dist_m < 1 || route->dist_m > INT64_C(1000000)) {
        return 0;
    }
    if (route->dur_min < 1 || route->dur_min > INT64_C(100000)) {
        return 0;
    }
    if (route->cost_cents < 0 || route->cost_cents > INT64_C(10000000)) {
        return 0;
    }
    return 1;
}

int dom_field_bounds(const char *field, int64_t *low, int64_t *high) {
    if (field == NULL) {
        return 0;
    }
    if (strcmp(field, "dist") == 0) {
        *low = 1;
        *high = INT64_C(1000000);
        return 1;
    }
    if (strcmp(field, "dur") == 0) {
        *low = 1;
        *high = INT64_C(100000);
        return 1;
    }
    if (strcmp(field, "cost") == 0) {
        *low = 0;
        *high = INT64_C(10000000);
        return 1;
    }
    return 0;
}

void dom_build(const ValueSet *values, Route *out) {
    const char *rid = val_text(values, "id");
    const char *mode = val_text(values, "mode");
    memcpy(out->id, rid, strlen(rid) + 1);
    out->mode = dom_mode_index(mode);
    out->dist_m = val_num(values, "dist");
    out->dur_min = val_num(values, "dur");
    out->cost_cents = val_num(values, "cost");
}
