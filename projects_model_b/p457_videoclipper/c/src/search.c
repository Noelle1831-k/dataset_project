#include "common.h"

bool srch_before(const Clip *left, const Clip *right, const char *sort_key,
                 bool descending) {
    if (strcmp(sort_key, "id") == 0) {
        const int comparison = strcmp(left->id, right->id);
        return descending ? comparison > 0 : comparison < 0;
    }
    int64_t a = 0;
    int64_t b = 0;
    if (strcmp(sort_key, "len") == 0) {
        a = dom_length_ms(left);
        b = dom_length_ms(right);
    } else if (strcmp(sort_key, "start") == 0) {
        a = left->start_ms;
        b = right->start_ms;
    } else if (strcmp(sort_key, "end") == 0) {
        a = left->end_ms;
        b = right->end_ms;
    } else if (strcmp(sort_key, "priority") == 0) {
        a = left->priority;
        b = right->priority;
    } else {
        a = left->score_bp;
        b = right->score_bp;
    }
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_select(const Registry *registry, const FilterQuery *query,
                Clip *rows, int row_cap, int *total) {
    const int capacity = reg_size(registry);
    Clip *matches = NULL;
    if (capacity > 0) {
        matches = (Clip *)malloc((size_t)capacity * sizeof(Clip));
        if (matches == NULL) {
            *total = 0;
            return 0;
        }
    }
    int matched = 0;
    for (int index = 0; index < capacity; ++index) {
        const Clip *clip = &registry->items[index];
        if (strcmp(query->source, "*") != 0 &&
            strcmp(clip->source, query->source) != 0) {
            continue;
        }
        const int64_t length = dom_length_ms(clip);
        if (length < query->min_len || length > query->max_len) {
            continue;
        }
        matches[matched] = *clip;
        matched += 1;
    }
    for (int index = 1; index < matched; ++index) {
        const Clip key = matches[index];
        int position = index;
        while (position > 0 &&
               srch_before(&key, &matches[position - 1],
                           query->sort_key, query->descending)) {
            matches[position] = matches[position - 1];
            position -= 1;
        }
        matches[position] = key;
    }
    int shown = matched;
    if (shown > query->limit) {
        shown = query->limit;
    }
    if (shown > row_cap) {
        shown = row_cap;
    }
    for (int index = 0; index < shown; ++index) {
        rows[index] = matches[index];
    }
    *total = matched;
    free(matches);
    return shown;
}
