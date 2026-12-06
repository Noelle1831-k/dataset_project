#ifndef ALGO_H
#define ALGO_H

#include "types.h"
#include <stdbool.h>

bool parse_pos_int64(const char *tok, int64_t *out);
RangeResult compute_range_stats(const Expense *expenses, size_t len, int64_t lo, int64_t hi);
StatsResult compute_summary_stats(const Expense *expenses, size_t len);
int cmp_cat_name(const void *a, const void *b);
int cmp_cat_top(const void *a, const void *b);

#endif
