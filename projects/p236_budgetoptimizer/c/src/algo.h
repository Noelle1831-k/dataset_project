#ifndef BUDGET_ALGO_H
#define BUDGET_ALGO_H

#include "types.h"

typedef struct CutPlan {
    Entry *chosen;
    size_t chosen_len;
    long long acc;
    int possible;
} CutPlan;

typedef struct CategoryTotal {
    char cat[MAX_CAT + 1];
    long long spent;
} CategoryTotal;

void fmt2(char *buf, size_t len, double value);
void pct_text(char *buf, size_t len, long long part, long long whole);
int cmp_value_desc(const void *a, const void *b);
void rank_expenses(const Entry *src, size_t n, Entry *dst, size_t *out_len);
CutPlan greedy_cut(const Entry *entries, size_t n, long long target);
int aggregate_categories(const Entry *entries, size_t n, CategoryTotal *out, size_t *out_len);
int top_categories(const CategoryTotal *totals, size_t n, size_t limit, CategoryTotal *out);
void balance_stats(const Entry *entries, size_t n, long long *mn, long long *mx, double *avg);
int binary_lookup(const char *const *ids, size_t n, const char *target);

#endif
