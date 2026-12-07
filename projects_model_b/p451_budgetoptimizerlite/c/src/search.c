#include "common.h"

static int cmp_rank(const void *left_ptr, const void *right_ptr) {
    const Envelope *left = (const Envelope *)left_ptr;
    const Envelope *right = (const Envelope *)right_ptr;
    int64_t left_util = dom_util_bps(left);
    int64_t right_util = dom_util_bps(right);
    if (left_util != right_util) {
        return (left_util < right_util) ? 1 : -1;
    }
    return strcmp(left->id, right->id);
}

void srch_sort(Envelope *items, size_t n) {
    if (n > 1) {
        qsort(items, n, sizeof(Envelope), cmp_rank);
    }
}

size_t srch_filter(const Registry *reg, const char *mode, int64_t min_bps,
                   int64_t max_bps, Envelope *out, size_t cap) {
    size_t count = 0;
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        const Envelope *env = &reg->items[index];
        int64_t util;
        if (!dom_matches(env, mode)) {
            continue;
        }
        util = dom_util_bps(env);
        if (util < min_bps || util > max_bps) {
            continue;
        }
        if (count < cap) {
            out[count] = *env;
            count += 1;
        }
    }
    srch_sort(out, count);
    return count;
}

size_t srch_count_over(const Envelope *items, size_t n) {
    size_t count = 0;
    size_t index;
    for (index = 0; index < n; index += 1) {
        if (items[index].spent > items[index].limit) {
            count += 1;
        }
    }
    return count;
}

size_t srch_topk(const Envelope *items, size_t n, size_t k, Envelope *out, size_t cap) {
    size_t count = 0;
    size_t index;
    size_t limit;
    for (index = 0; index < n && count < cap; index += 1) {
        out[count] = items[index];
        count += 1;
    }
    srch_sort(out, count);
    limit = (count < k) ? count : k;
    return limit;
}
