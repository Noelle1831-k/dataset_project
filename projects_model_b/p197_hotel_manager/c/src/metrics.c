#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int value_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[REG_MAX];
    if (count > REG_MAX) {
        count = REG_MAX;
    }
    for (int i = 0; i < count; ++i) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(ordered[0]), value_compare);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

StatusCode met_report(const CoreState *state, char *out, size_t cap) {
    if (!state->initialized) {
        snprintf(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    int64_t rates[REG_MAX];
    int active = srch_active_rates((Registry *)&state->registry, rates, REG_MAX);
    int64_t occupancy = (int64_t)active * 10000 / state->rooms;
    snprintf(out, cap,
             "REPORT cash=%" PRId64 " day=%d rating=%" PRId64
             " active=%d completed=%d cancelled=%d revenue=%" PRId64
             " occupancy_bp=%" PRId64 " mean_rate=%" PRId64
             " median_rate=%" PRId64 " top=%s",
             state->cash, state->day, state->rating, active,
             state->completed, state->cancelled, state->revenue, occupancy,
             met_mean(rates, active), met_median(rates, active),
             srch_top_booking((Registry *)&state->registry));
    return ST_OK;
}
