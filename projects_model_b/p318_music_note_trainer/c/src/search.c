#include "common.h"

static const Exercise *srch_lookup(const Registry *reg, const char *eid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, eid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool srch_in_mode(const Exercise *ex, const char *mode) {
    if (strcmp(mode, "ALL") == 0) {
        return true;
    }
    if (strcmp(mode, "NOTE") == 0) {
        return ex->mode == MODE_NOTE;
    }
    if (strcmp(mode, "INTERVAL") == 0) {
        return ex->mode == MODE_INTERVAL;
    }
    return false;
}

int srch_filter(const Registry *reg, const char *mode, int64_t min_level, int64_t max_level,
                const Exercise **out, int cap) {
    const char *ids[REG_MAX_ITEMS];
    int total = reg_sorted_ids(reg, ids, REG_MAX_ITEMS);
    int used = 0;
    for (int i = 0; i < total && used < cap; i++) {
        const Exercise *ex = srch_lookup(reg, ids[i]);
        if (ex == NULL) {
            continue;
        }
        if (ex->level < min_level || ex->level > max_level) {
            continue;
        }
        if (!srch_in_mode(ex, mode)) {
            continue;
        }
        out[used] = ex;
        used++;
    }
    return used;
}

int64_t srch_metric_value(const Exercise *ex, const char *by) {
    if (strcmp(by, "STREAK") == 0) {
        return ex->best_streak;
    }
    if (strcmp(by, "ATTEMPTS") == 0) {
        return ex->attempts;
    }
    return dom_accuracy_bp(ex->correct, ex->attempts);
}

static int srch_compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->accuracy != b->accuracy) {
        return a->accuracy > b->accuracy ? -1 : 1;
    }
    if (a->attempts != b->attempts) {
        return a->attempts > b->attempts ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

int srch_leaderboard(const Registry *reg, int64_t k, const char *by, RankRow *out, int cap) {
    const char *ids[REG_MAX_ITEMS];
    int total = reg_sorted_ids(reg, ids, REG_MAX_ITEMS);
    int used = 0;
    for (int i = 0; i < total && used < cap; i++) {
        const Exercise *ex = srch_lookup(reg, ids[i]);
        if (ex == NULL) {
            continue;
        }
        out[used].value = srch_metric_value(ex, by);
        out[used].accuracy = dom_accuracy_bp(ex->correct, ex->attempts);
        out[used].attempts = ex->attempts;
        out[used].eid = ex->id;
        used++;
    }
    qsort(out, (size_t)used, sizeof(RankRow), srch_compare_rows);
    if (k < (int64_t)used) {
        return (int)k;
    }
    return used;
}
