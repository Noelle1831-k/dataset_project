#include "common.h"

bool srch_metric_value(const Pilot *pilot, const char *metric, int64_t *value) {
    if (strcmp(metric, "score") == 0) {
        *value = pilot->score;
    } else if (strcmp(metric, "kills") == 0) {
        *value = pilot->kills;
    } else if (strcmp(metric, "hull") == 0) {
        *value = pilot->hull;
    } else {
        return false;
    }
    return true;
}

static bool comes_first(const Pilot *left, const Pilot *right,
                        const char *metric) {
    int64_t left_value = 0;
    int64_t right_value = 0;
    srch_metric_value(left, metric, &left_value);
    srch_metric_value(right, metric, &right_value);
    if (left_value != right_value) return left_value > right_value;
    return strcmp(left->ident, right->ident) < 0;
}

int srch_rank(const Registry *registry, const char *metric, int64_t limit,
              const Pilot **ordered) {
    int count = 0;
    for (int i = 0; i < registry->pilot_count; ++i) {
        ordered[count++] = &registry->pilots[i];
    }
    for (int i = 1; i < count; ++i) {
        const Pilot *key = ordered[i];
        int j = i - 1;
        while (j >= 0 && !comes_first(ordered[j], key, metric)) {
            ordered[j + 1] = ordered[j];
            --j;
        }
        ordered[j + 1] = key;
    }
    if ((int64_t)count > limit) count = (int)limit;
    return count;
}

int64_t srch_active_count(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->pilot_count; ++i) {
        const Pilot *pilot = &registry->pilots[i];
        if (pilot->status == PILOT_ACTIVE && pilot->hull > 0) total += 1;
    }
    return total;
}

int64_t srch_count_status(const Registry *registry, SectorState status) {
    int64_t total = 0;
    for (int i = 0; i < registry->sector_count; ++i) {
        if (registry->sectors[i].status == status) total += 1;
    }
    return total;
}

int64_t srch_total_power(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->pilot_count; ++i) {
        const Pilot *pilot = &registry->pilots[i];
        if (pilot->status == PILOT_ACTIVE && pilot->hull > 0) {
            total += pilot->ship * pilot->hull;
        }
    }
    return total;
}
