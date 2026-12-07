#include "common.h"

bool srch_rank_less(const Trip *left, const Trip *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->dist != right->dist) {
        return left->dist > right->dist;
    }
    return left->id < right->id;
}

static bool matches(const Trip *trip, bool has_route, const char *route, bool has_min, int64_t low,
                    bool has_max, int64_t high, bool has_status, const char *status) {
    if (has_route && strcmp(trip->route, route) != 0) {
        return false;
    }
    if (has_status && strcmp(trip->status, status) != 0) {
        return false;
    }
    if (has_min && trip->score < low) {
        return false;
    }
    if (has_max && trip->score > high) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *reg, bool has_route, const char *route, bool has_min, int64_t low,
                bool has_max, int64_t high, bool has_status, const char *status, bool descending,
                const Trip **out, int cap) {
    const Trip *pool[MAX_TRIPS];
    int pool_size = reg_ordered(reg, descending, pool, MAX_TRIPS);
    int found = 0;
    int i;
    for (i = 0; i < pool_size && found < cap; i++) {
        if (matches(pool[i], has_route, route, has_min, low, has_max, high, has_status, status)) {
            out[found] = pool[i];
            found += 1;
        }
    }
    return found;
}

static int rank_cmp(const void *left, const void *right) {
    const Trip *a = *(const Trip *const *)left;
    const Trip *b = *(const Trip *const *)right;
    if (srch_rank_less(a, b)) {
        return -1;
    }
    if (srch_rank_less(b, a)) {
        return 1;
    }
    return 0;
}

int srch_topk(const Registry *reg, int64_t k, bool has_route, const char *route, bool has_status,
              const char *status, const Trip **out, int cap) {
    const Trip *pool[MAX_TRIPS];
    int pool_size;
    int keep;
    int i;
    if (k <= 0) {
        return 0;
    }
    pool_size = srch_filter(reg, has_route, route, false, 0, false, 0, has_status, status, false,
                            pool, MAX_TRIPS);
    qsort(pool, (size_t)pool_size, sizeof(const Trip *), rank_cmp);
    keep = pool_size < cap ? pool_size : cap;
    if ((int64_t)keep > k) {
        keep = (int)k;
    }
    for (i = 0; i < keep; i++) {
        out[i] = pool[i];
    }
    return keep;
}
