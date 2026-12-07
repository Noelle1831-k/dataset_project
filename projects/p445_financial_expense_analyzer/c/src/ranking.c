#include "app.h"

/* Deterministic comparators: amount descending, then id ascending. */

int expense_cmp(const void *left, const void *right) {
    const Expense *a = (const Expense *)left;
    const Expense *b = (const Expense *)right;
    if (a->amount != b->amount) {
        if (a->amount > b->amount) {
            return -1;
        }
        return 1;
    }
    if (a->eid < b->eid) {
        return -1;
    }
    if (a->eid > b->eid) {
        return 1;
    }
    return 0;
}

int amount_cmp(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int sort_expenses(Expense *items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Expense), expense_cmp);
    }
    return count;
}

int sort_amounts(long long *values, int count) {
    if (count > 1) {
        qsort(values, (size_t)count, sizeof(long long), amount_cmp);
    }
    return count;
}
