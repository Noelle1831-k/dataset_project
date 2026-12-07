#include "common.h"

int srch_filter(const Registry *reg, const Scope *scope, Expense out[], int max) {
    int n = 0;
    int i;
    for (i = 0; i < reg->n_records && n < max; i += 1) {
        if (dom_in_scope(&reg->records[i], scope)) {
            out[n] = reg->records[i];
            n += 1;
        }
    }
    return n;
}

static int row_cmp(const void *a, const void *b) {
    const RankRow *left = (const RankRow *)a;
    const RankRow *right = (const RankRow *)b;
    if (left->cents != right->cents) {
        return left->cents > right->cents ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

int srch_rank(const Registry *reg, int k, RankRow rows[], int max, int64_t *total,
              int *categories) {
    char names[MAX_CATS][CAT_MAX];
    int ncats = reg_categories(reg, names, MAX_CATS);
    int64_t sum = 0;
    int i;
    int limit;
    if (ncats > max) {
        ncats = max;
    }
    for (i = 0; i < ncats; i += 1) {
        snprintf(rows[i].name, CAT_MAX, "%s", names[i]);
        rows[i].cents = reg_spend_for(reg, names[i]);
        rows[i].rank = 0;
        rows[i].share = 0;
        sum += rows[i].cents;
    }
    qsort(rows, (size_t)ncats, sizeof(RankRow), row_cmp);
    limit = ncats;
    if (k < limit) {
        limit = k;
    }
    for (i = 0; i < limit; i += 1) {
        rows[i].rank = (int64_t)i + 1;
        rows[i].share = sum > 0 ? rows[i].cents * 10000 / sum : 0;
    }
    *total = sum;
    *categories = ncats;
    return limit;
}

int64_t srch_scan_days(const Expense rows[], int n) {
    int64_t best = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        if (rows[i].day > best) {
            best = rows[i].day;
        }
    }
    return best;
}
