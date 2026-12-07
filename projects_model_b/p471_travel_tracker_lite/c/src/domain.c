#include "common.h"

int64_t dom_score(int64_t budget, int64_t days) {
    int64_t daily = 0;
    int64_t scaled = 0;
    if (days <= 0) {
        return 0;
    }
    daily = budget / days;
    scaled = daily * SCORE_UNIT;
    return scaled < SCORE_CAP ? scaled : SCORE_CAP;
}

int dom_mode(const char *text) {
    if (text != NULL && strcmp(text, "PAST") == 0) {
        return MODE_PAST;
    }
    if (text != NULL && strcmp(text, "PLANNED") == 0) {
        return MODE_PLANNED;
    }
    return -1;
}

StatusCode dom_build(const char *id, const char *dest, int64_t days, int64_t budget,
                     int mode, Trip *out) {
    if (mode != MODE_PAST && mode != MODE_PLANNED) {
        return ST_BAD_ARG;
    }
    if (days < DAYS_MIN || days > DAYS_MAX || budget < BUDGET_MIN || budget > BUDGET_MAX) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(Trip));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->dest, sizeof(out->dest), "%s", dest);
    out->days = days;
    out->budget = budget;
    out->mode = mode;
    out->score = dom_score(budget, days);
    return ST_OK;
}
