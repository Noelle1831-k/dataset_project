#include "app.h"

int matches_tier(const Skill *skill, const char *wanted) {
    if (strcmp(wanted, "ALL") == 0) {
        return 1;
    }
    return strcmp(tier_for(difficulty(skill)), wanted) == 0;
}

static int compare_id(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

static int compare_id_only(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int query_tier(const Store *store, const char *wanted, Skill *out, int capacity, int *count) {
    int filled = 0;
    for (int index = 0; index < store->count; index++) {
        const Skill *skill = &store->items[index];
        if (!matches_tier(skill, wanted)) {
            continue;
        }
        if (filled >= capacity) {
            return fail_with("ERR CAP");
        }
        out[filled] = *skill;
        filled += 1;
    }
    qsort(out, (size_t)filled, sizeof(Skill), compare_id_only);
    *count = filled;
    return 1;
}

int query_range(const Store *store, int low, int high, Skill *out, int capacity, int *count) {
    int filled = 0;
    for (int index = 0; index < store->count; index++) {
        const Skill *skill = &store->items[index];
        int score = difficulty(skill);
        if (score < low || score > high) {
            continue;
        }
        if (filled >= capacity) {
            return fail_with("ERR CAP");
        }
        out[filled] = *skill;
        filled += 1;
    }
    qsort(out, (size_t)filled, sizeof(Skill), compare_id);
    *count = filled;
    return 1;
}
