#include "app.h"

int compare_rank(const void *a, const void *b) {
    const Entry *left = *(Entry *const *)a;
    const Entry *right = *(Entry *const *)b;
    if (left->cents != right->cents) {
        return left->cents > right->cents ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int compare_cat_total(const void *a, const void *b) {
    const CatTotal *left = (const CatTotal *)a;
    const CatTotal *right = (const CatTotal *)b;
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    return strcmp(left->cat, right->cat);
}

CutPlan greedy_cut(Entry **expenses, int n, long long target) {
    CutPlan plan;
    int i = 0;
    plan.possible = 0;
    plan.chosen_count = 0;
    plan.acc = 0;
    plan.max_cut = 0;
    plan.chosen = (Entry **)malloc((size_t)(n + 1) * sizeof(Entry *));
    if (plan.chosen == NULL) {
        return plan;
    }
    qsort(expenses, (size_t)n, sizeof(Entry *), compare_rank);
    for (i = 0; i < n; i += 1) {
        Entry *cand = expenses[i];
        if (cand->cents <= 0) {
            continue;
        }
        plan.chosen[plan.chosen_count] = cand;
        plan.chosen_count += 1;
        plan.acc += cand->cents;
        if (plan.acc >= target) {
            plan.possible = 1;
            return plan;
        }
    }
    for (i = 0; i < n; i += 1) {
        plan.max_cut += expenses[i]->cents;
    }
    return plan;
}

void sort_categories(CatTotal *items, int n) {
    qsort(items, (size_t)n, sizeof(CatTotal), compare_cat_total);
}
