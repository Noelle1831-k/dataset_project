#include "app.h"

int rank_compare(const void *lhs, const void *rhs) {
    const Skill *left = *(const Skill *const *)lhs;
    const Skill *right = *(const Skill *const *)rhs;
    if (left->total_points != right->total_points) {
        return left->total_points > right->total_points ? -1 : 1;
    }
    if (left->best != right->best) {
        return left->best > right->best ? -1 : 1;
    }
    if (left->total_reps != right->total_reps) {
        return left->total_reps > right->total_reps ? -1 : 1;
    }
    return strcmp(left->sid, right->sid);
}

void ranking_top(Store *store, int k, const char *category) {
    Skill *pool[MAX_SKILLS];
    int n = store_collect(store, category, pool, MAX_SKILLS);
    int limit = k;
    int pos;
    qsort(pool, (size_t)n, sizeof(Skill *), rank_compare);
    if (limit > n) {
        limit = n;
    }
    for (pos = 0; pos < limit; pos++) {
        printf("R %d %s %lld %lld %d\n", pos + 1, pool[pos]->sid, pool[pos]->total_points,
               pool[pos]->best, progress_of(pool[pos]));
    }
    printf("END TOP %d\n", limit);
}

void ranking_best_id(Store *store, char *out, int out_size) {
    Skill *pool[MAX_SKILLS];
    int n = store_collect(store, NULL, pool, MAX_SKILLS);
    if (n == 0) {
        snprintf(out, (size_t)out_size, "-");
        return;
    }
    qsort(pool, (size_t)n, sizeof(Skill *), rank_compare);
    snprintf(out, (size_t)out_size, "%s", pool[0]->sid);
}
