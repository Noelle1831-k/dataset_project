#include "common.h"

int srch_resolve_sport(const char *token, char *out, size_t cap) {
    size_t length = strlen(token);
    if (length == 0 || length + 1 > cap) {
        return EC_ARG;
    }
    for (size_t i = 0; i <= length; i += 1) {
        out[i] = (char)toupper((unsigned char)token[i]);
    }
    if (strcmp(out, "*") == 0) {
        return EC_NONE;
    }
    if (!dom_is_sport(out)) {
        return EC_SPORT;
    }
    return EC_NONE;
}

int64_t srch_score(const Athlete *athlete) {
    return met_score(athlete);
}

bool srch_passes(const Athlete *athlete, const char *sport, int64_t min_score) {
    if (strcmp(sport, "*") != 0 && strcmp(athlete->sport, sport) != 0) {
        return false;
    }
    return srch_score(athlete) >= min_score;
}

static int cmp_rank(const void *left, const void *right) {
    Athlete *const *a = (Athlete *const *)left;
    Athlete *const *b = (Athlete *const *)right;
    int64_t left_score = srch_score(*a);
    int64_t right_score = srch_score(*b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp((*a)->aid, (*b)->aid);
}

int srch_filter(Registry *reg, const char *sport, int64_t min_score, Athlete **out, int cap) {
    Athlete *ordered[MAX_ATHLETES];
    int total = reg_collect(reg, ordered, MAX_ATHLETES);
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        if (count < cap && srch_passes(ordered[i], sport, min_score)) {
            out[count] = ordered[i];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(Athlete *), cmp_rank);
    return count;
}

int srch_leader(Registry *reg, int limit, Athlete **out, int cap) {
    Athlete *ordered[MAX_ATHLETES];
    int total = reg_collect(reg, ordered, MAX_ATHLETES);
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        if (ordered[i]->sample_count > 0) {
            out[count] = ordered[i];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(Athlete *), cmp_rank);
    if (count > limit) {
        count = limit;
    }
    if (count > cap) {
        count = cap;
    }
    return count;
}
