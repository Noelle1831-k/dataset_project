#include "common.h"

bool srch_matches(const Trip *trip, const FilterSpec *spec) {
    if (spec->has_mode && trip->mode != spec->mode) {
        return false;
    }
    if (spec->has_min_days && trip->days < spec->min_days) {
        return false;
    }
    if (spec->has_max_days && trip->days > spec->max_days) {
        return false;
    }
    if (spec->has_min_score && trip->score < spec->min_score) {
        return false;
    }
    return true;
}

static int cmp_rows(const Trip *left, const Trip *right, const char *sort_key, bool desc) {
    int64_t delta = 0;
    if (strcmp(sort_key, "days") == 0) {
        delta = left->days - right->days;
    } else if (strcmp(sort_key, "budget") == 0) {
        delta = left->budget - right->budget;
    } else if (strcmp(sort_key, "score") == 0) {
        delta = left->score - right->score;
    } else {
        int order = strcmp(left->id, right->id);
        if (order == 0) {
            return 0;
        }
        return desc ? -order : order;
    }
    if (delta != 0) {
        return desc ? (delta > 0 ? -1 : 1) : (delta < 0 ? -1 : 1);
    }
    return strcmp(left->id, right->id);
}

static void sort_rows(Trip *rows, int count, const char *sort_key, bool desc) {
    int i = 0;
    int j = 0;
    for (i = 1; i < count; i++) {
        Trip held = rows[i];
        j = i - 1;
        while (j >= 0 && cmp_rows(&rows[j], &held, sort_key, desc) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = held;
    }
}

int srch_select(const Registry *reg, const FilterSpec *spec, const char *sort_key,
                bool descending, int64_t limit, Trip *out, int cap) {
    int index = 0;
    int count = 0;
    for (index = 0; index < reg->count && count < cap; index++) {
        if (srch_matches(&reg->items[index], spec)) {
            out[count++] = reg->items[index];
        }
    }
    sort_rows(out, count, sort_key, descending);
    if (limit >= 0 && limit < count) {
        count = (int)limit;
    }
    return count;
}

int srch_leaderboard(const Registry *reg, int64_t top, Trip *out, int cap) {
    int index = 0;
    int count = 0;
    int i = 0;
    int j = 0;
    for (index = 0; index < reg->count && count < cap; index++) {
        out[count++] = reg->items[index];
    }
    for (i = 1; i < count; i++) {
        Trip held = out[i];
        j = i - 1;
        while (j >= 0 && (out[j].score < held.score ||
                          (out[j].score == held.score && strcmp(out[j].id, held.id) > 0))) {
            out[j + 1] = out[j];
            j--;
        }
        out[j + 1] = held;
    }
    if (top < count) {
        count = (int)top;
    }
    return count;
}
