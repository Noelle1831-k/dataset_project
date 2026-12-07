#include "common.h"

static int compare_i64(int64_t left, int64_t right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int compare_label(const char *left, const char *right) {
    return strcmp(left, right);
}

int srch_compare(const Scene *left, const Scene *right, SortMode mode) {
    int result = 0;
    if (mode == SORT_SCORE) {
        result = compare_i64(left->score, right->score);
    } else if (mode == SORT_ID) {
        result = compare_label(left->ident, right->ident);
    } else {
        result = compare_i64(left->start, right->start);
    }
    if (result != 0) {
        return result;
    }
    if (mode == SORT_START) {
        result = compare_i64(left->score, right->score);
    } else {
        result = compare_i64(left->start, right->start);
    }
    if (result != 0) {
        return result;
    }
    return compare_label(left->ident, right->ident);
}

bool srch_filter(const Scene *items, size_t count, int64_t low, int64_t high,
                 const char *label, SortMode mode, bool descending, Scene **out,
                 size_t *out_count) {
    Scene *selected = (Scene *)malloc((count == 0 ? 1 : count) * sizeof(Scene));
    if (selected == NULL) {
        *out = NULL;
        *out_count = 0;
        return false;
    }
    size_t used = 0;
    for (size_t index = 0; index < count; index++) {
        if (items[index].score < low || items[index].score > high) {
            continue;
        }
        if (label != NULL && strcmp(items[index].label, label) != 0) {
            continue;
        }
        selected[used++] = items[index];
    }
    for (size_t index = 1; index < used; index++) {
        Scene key = selected[index];
        size_t position = index;
        while (position > 0) {
            int result = srch_compare(&selected[position - 1], &key, mode);
            if (descending) {
                result = -result;
            }
            if (result <= 0) {
                break;
            }
            selected[position] = selected[position - 1];
            position--;
        }
        selected[position] = key;
    }
    *out = selected;
    *out_count = used;
    return true;
}

bool srch_leaderboard(const Scene *items, size_t count, size_t limit, Scene **out,
                      size_t *out_count) {
    Scene *selected = (Scene *)malloc((count == 0 ? 1 : count) * sizeof(Scene));
    if (selected == NULL) {
        *out = NULL;
        *out_count = 0;
        return false;
    }
    for (size_t index = 0; index < count; index++) {
        selected[index] = items[index];
    }
    for (size_t index = 1; index < count; index++) {
        Scene key = selected[index];
        size_t position = index;
        while (position > 0) {
            const Scene *prior = &selected[position - 1];
            int result = compare_i64(key.score, prior->score);
            if (result == 0) {
                result = compare_i64(prior->start, key.start);
            }
            if (result == 0) {
                result = compare_label(prior->ident, key.ident);
            }
            if (result <= 0) {
                break;
            }
            selected[position] = selected[position - 1];
            position--;
        }
        selected[position] = key;
    }
    *out = selected;
    *out_count = count < limit ? count : limit;
    return true;
}
