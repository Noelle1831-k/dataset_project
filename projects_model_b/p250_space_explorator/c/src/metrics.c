#include "common.h"

const char *met_grade(int64_t bp) {
    if (bp >= 9000) {
        return "EXEMPLARY";
    }
    if (bp >= 7000) {
        return "PROFICIENT";
    }
    if (bp >= 5000) {
        return "PASS";
    }
    return "REMEDIAL";
}

static int met_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Stats met_compute(const Body *vals, int count) {
    Stats stats;
    stats.count = (int64_t)count;
    stats.avg_hazard = 0;
    stats.median_orbit = 0;
    stats.p90_hazard = 0;
    if (count <= 0) {
        return stats;
    }
    int64_t total = 0;
    int64_t *orbits = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    int64_t *hazards = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (orbits == NULL || hazards == NULL) {
        free(orbits);
        free(hazards);
        return stats;
    }
    for (int i = 0; i < count; ++i) {
        total += vals[i].hazard;
        orbits[i] = vals[i].orbit;
        hazards[i] = vals[i].hazard;
    }
    stats.avg_hazard = total / stats.count;
    qsort(orbits, (size_t)count, sizeof(int64_t), met_cmp_i64);
    int64_t mid = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median_orbit = orbits[mid];
    } else {
        stats.median_orbit = (orbits[mid - 1] + orbits[mid]) / 2;
    }
    qsort(hazards, (size_t)count, sizeof(int64_t), met_cmp_i64);
    int64_t rank = (9 * stats.count + 9) / 10;
    stats.p90_hazard = hazards[rank - 1];
    free(orbits);
    free(hazards);
    return stats;
}

void met_report(const Registry *reg) {
    Stats stats = met_compute(reg->items, reg->count);
    printf("REPORT %" PRId64, stats.count);
    for (int i = 0; i < KIND_COUNT; ++i) {
        printf(" %" PRId64, reg_kind_count(reg, i));
    }
    printf(" %" PRId64, stats.avg_hazard);
    printf(" %" PRId64, stats.median_orbit);
    printf(" %" PRId64 "\n", stats.p90_hazard);
}
