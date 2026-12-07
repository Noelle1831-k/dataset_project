#include "common.h"

static int cmp_athlete_ptr(const void *left, const void *right) {
    Athlete *const *a = (Athlete *const *)left;
    Athlete *const *b = (Athlete *const *)right;
    return strcmp((*a)->aid, (*b)->aid);
}

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->sample_total = 0;
}

Athlete *reg_find(Registry *reg, const char *aid) {
    for (int i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->athletes[i].aid, aid) == 0) {
            return &reg->athletes[i];
        }
    }
    return NULL;
}

int reg_add(Registry *reg, const Athlete *athlete) {
    if (reg_find(reg, athlete->aid) != NULL) {
        return EC_DUP_ID;
    }
    if (reg->count >= MAX_ATHLETES) {
        return EC_FULL;
    }
    reg->athletes[reg->count] = *athlete;
    reg->count += 1;
    return EC_NONE;
}

int reg_store_sample(Registry *reg, Athlete *athlete, int64_t tick, const char *joint, int64_t angle, int64_t *accuracy) {
    int rc = dom_append_sample(athlete, tick, joint, angle, accuracy);
    if (rc != EC_NONE) {
        return rc;
    }
    reg->sample_total += 1;
    return EC_NONE;
}

int reg_collect(Registry *reg, Athlete **out, int cap) {
    int count = reg->count < cap ? reg->count : cap;
    for (int i = 0; i < count; i += 1) {
        out[i] = &reg->athletes[i];
    }
    qsort(out, (size_t)count, sizeof(Athlete *), cmp_athlete_ptr);
    return count;
}

int reg_scored_count(Registry *reg) {
    int count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        if (reg->athletes[i].sample_count > 0) {
            count += 1;
        }
    }
    return count;
}

bool reg_empty(Registry *reg) {
    return reg->count == 0;
}
