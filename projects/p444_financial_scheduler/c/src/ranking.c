#include "app.h"

bool rank_less(const Entry *left, const Entry *right) {
    if (left->amount != right->amount) {
        return left->amount > right->amount;
    }
    if (left->day != right->day) {
        return left->day < right->day;
    }
    return strcmp(left->id, right->id) < 0;
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Entry *left = *(const Entry * const *)left_ptr;
    const Entry *right = *(const Entry * const *)right_ptr;
    if (rank_less(left, right)) {
        return -1;
    }
    if (rank_less(right, left)) {
        return 1;
    }
    return 0;
}

Entry **ordered_entries(const Store *store, int low, int high, const char *kind, int *count) {
    Entry **rows = scan(store, low, high, kind, count);
    if (*count > 1) {
        qsort(rows, (size_t)*count, sizeof(Entry *), compare_rank);
    }
    return rows;
}

Entry **rank_schedule(const Store *store, int low, int high, int limit, const char *kind, int *shown_count, int *total) {
    Entry **ordered = ordered_entries(store, low, high, kind, total);
    *shown_count = 0;
    if (*total == 0) {
        free(ordered);
        return NULL;
    }
    int take = limit < *total ? limit : *total;
    Entry **shown = (Entry **)malloc(sizeof(Entry *) * (size_t)take);
    for (int index = 0; index < take; ++index) {
        shown[index] = ordered[index];
    }
    *shown_count = take;
    free(ordered);
    return shown;
}
