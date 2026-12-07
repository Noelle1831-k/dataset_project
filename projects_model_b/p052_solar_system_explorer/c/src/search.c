#include "common.h"

size_t srch_filter(const Mission *source, size_t count, const char *body,
                   Mission *out, size_t capacity) {
    size_t used = 0;
    for (size_t index = 0; index < count && used < capacity; ++index) {
        if (body == NULL || strcmp(source[index].at, body) == 0) out[used++] = source[index];
    }
    return used;
}

static i64 primary_value(const Mission *mission, SortKey key) {
    if (key == SORT_FUEL) return mission->fuel;
    if (key == SORT_HULL) return mission->hull;
    return mission->science;
}

static bool comes_before(const Mission *left, const Mission *right, SortKey key, bool descending) {
    if (key == SORT_ID) {
        const int order = strcmp(left->mid, right->mid);
        if (order == 0) return false;
        return descending ? order > 0 : order < 0;
    }
    const i64 a = primary_value(left, key);
    const i64 b = primary_value(right, key);
    if (a != b) return descending ? a > b : a < b;
    return strcmp(left->mid, right->mid) < 0;
}

size_t srch_rank(const Mission *source, size_t count, SortKey key, bool descending,
                 size_t top, Mission *out, size_t capacity) {
    size_t used = 0;
    for (size_t index = 0; index < count && used < capacity; ++index) out[used++] = source[index];
    for (size_t index = 1; index < used; ++index) {
        Mission current = out[index];
        size_t slot = index;
        while (slot > 0 && !comes_before(&out[slot - 1], &current, key, descending)) {
            out[slot] = out[slot - 1];
            --slot;
        }
        out[slot] = current;
    }
    if (used > top) used = top;
    return used;
}
