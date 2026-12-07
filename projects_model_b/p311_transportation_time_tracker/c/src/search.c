#include "common.h"

static bool matches(const Trip *trip, const char *mode, const char *status,
                    int64_t low, int64_t high) {
    if (mode[0] != '\0' && strcmp(trip->mode, mode) != 0) {
        return false;
    }
    if (status[0] != '\0' && strcmp(dom_status_name(trip->status), status) != 0) {
        return false;
    }
    return trip->distance_m >= low && trip->distance_m <= high;
}

static int64_t sort_value(const Trip *trip, const char *sort_key) {
    if (strcmp(sort_key, "distance") == 0) {
        return trip->distance_m;
    }
    if (strcmp(sort_key, "estimate") == 0) {
        return trip->estimate_min;
    }
    if (strcmp(sort_key, "actual") == 0) {
        return trip->actual_min;
    }
    return 0;
}

static bool comes_before(const Trip *left, const Trip *right,
                         const char *sort_key, const char *order) {
    if (strcmp(sort_key, "id") == 0) {
        int cmp = strcmp(left->tid, right->tid);
        return strcmp(order, "desc") == 0 ? cmp > 0 : cmp < 0;
    }
    int64_t a = sort_value(left, sort_key);
    int64_t b = sort_value(right, sort_key);
    if (a != b) {
        return strcmp(order, "desc") == 0 ? a > b : a < b;
    }
    return strcmp(left->tid, right->tid) < 0;
}

int srch_select(const Registry *registry, const char *mode, const char *status,
                int64_t low, int64_t high, const char *sort_key,
                const char *order, int64_t limit, const Trip *output[],
                int output_cap) {
    int count = 0;
    for (int i = 0; i < registry->count && count < output_cap; ++i) {
        const Trip *trip = &registry->items[i];
        if (matches(trip, mode, status, low, high)) {
            output[count++] = trip;
        }
    }
    for (int i = 1; i < count; ++i) {
        const Trip *key = output[i];
        int j = i - 1;
        while (j >= 0 && comes_before(key, output[j], sort_key, order)) {
            output[j + 1] = output[j];
            j -= 1;
        }
        output[j + 1] = key;
    }
    if (limit > 0 && limit < count) {
        count = (int)limit;
    }
    return count;
}
