#include "common.h"

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const Reaction *left = (const Reaction *)left_ptr;
    const Reaction *right = (const Reaction *)right_ptr;
    if (left->score != right->score) {
        return left->score < right->score ? 1 : -1;
    }
    if (left->last_yield != right->last_yield) {
        return left->last_yield < right->last_yield ? 1 : -1;
    }
    return strcmp(left->ident, right->ident);
}

int srch_rank_all(Reaction *items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Reaction), srch_compare);
    }
    return count;
}

int srch_top_k(const Reaction *items, int count, int k, Ranked **out) {
    Reaction *copy = NULL;
    if (count > 0) {
        copy = (Reaction *)malloc(sizeof(Reaction) * (size_t)count);
        if (copy == NULL) {
            return -1;
        }
        memcpy(copy, items, sizeof(Reaction) * (size_t)count);
    }
    srch_rank_all(copy, count);
    int limit = k < 0 ? 0 : (k > count ? count : k);
    Ranked *ranked = NULL;
    if (limit > 0) {
        ranked = (Ranked *)malloc(sizeof(Ranked) * (size_t)limit);
        if (ranked == NULL) {
            free(copy);
            return -1;
        }
        for (int index = 0; index < limit; ++index) {
            ranked[index].position = index + 1;
            ranked[index].item = copy[index];
        }
    }
    free(copy);
    *out = ranked;
    return limit;
}

int srch_filter_range(const Reaction *items, int count, i64 low, i64 high,
                      Reaction **out) {
    Reaction *matches = NULL;
    int found = 0;
    if (count > 0 && low <= high) {
        matches = (Reaction *)malloc(sizeof(Reaction) * (size_t)count);
        if (matches == NULL) {
            return -1;
        }
        for (int index = 0; index < count; ++index) {
            if (items[index].score >= low && items[index].score <= high) {
                matches[found++] = items[index];
            }
        }
        srch_rank_all(matches, found);
    }
    *out = matches;
    return found;
}

i64 srch_count_at_least(const Reaction *items, int count, i64 threshold) {
    i64 total = 0;
    for (int index = 0; index < count; ++index) {
        if (items[index].score >= threshold) {
            total += 1;
        }
    }
    return total;
}
