#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Skill *a = (const Skill *)left;
    const Skill *b = (const Skill *)right;
    int left_score = difficulty(a);
    int right_score = difficulty(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

int position_rows(const Store *store, int limit, RankRow *out, int capacity, int *count) {
    Skill ordered[MAX_SKILLS];
    int total = store_size(store);
    for (int index = 0; index < total; index++) {
        ordered[index] = store->items[index];
    }
    qsort(ordered, (size_t)total, sizeof(Skill), compare_rank);
    int position = 1;
    int filled = 0;
    for (int index = 0; index < total; index++) {
        if (position > limit) {
            break;
        }
        if (filled >= capacity) {
            return fail_with("ERR CAP");
        }
        out[filled].position = position;
        out[filled].skill = ordered[index];
        out[filled].score = difficulty(&out[filled].skill);
        snprintf(out[filled].tier, sizeof(out[filled].tier), "%s", tier_for(out[filled].score));
        filled += 1;
        position += 1;
    }
    *count = filled;
    return 1;
}
