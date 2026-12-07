#include "common.h"

bool dom_build_series(const char *ident, const char *name, const char *group,
                      Series *series, Error *error) {
    if (group == NULL || group[0] == '\0' || group[1] != '\0' ||
        (group[0] != 'X' && group[0] != 'Y' && group[0] != 'Z')) {
        err_set(error, "GROUP");
        return false;
    }
    memset(series, 0, sizeof(*series));
    snprintf(series->ident, sizeof(series->ident), "%s", ident);
    snprintf(series->name, sizeof(series->name), "%s", name);
    series->group = group[0];
    series->sample_count = 0;
    return true;
}

bool dom_eligible(const Series *left, const Series *right) {
    int shared = left->sample_count < right->sample_count
        ? left->sample_count : right->sample_count;
    return shared >= 3;
}

const char *dom_strength(int64_t basis_points) {
    int64_t magnitude = basis_points < 0 ? -basis_points : basis_points;
    if (magnitude == 0) {
        return "none";
    }
    if (magnitude < 3000) {
        return "weak";
    }
    if (magnitude < 7000) {
        return "moderate";
    }
    return "strong";
}

const char *dom_direction(int64_t basis_points) {
    if (basis_points > 0) {
        return "positive";
    }
    if (basis_points < 0) {
        return "negative";
    }
    return "none";
}
