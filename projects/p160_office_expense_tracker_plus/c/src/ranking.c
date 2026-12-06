#include "app.h"

static int compare_rank(const void *a, const void *b) {
    const Expense *left = (const Expense *)a;
    const Expense *right = (const Expense *)b;
    if (left->amount != right->amount) {
        if (left->amount > right->amount) {
            return -1;
        }
        return 1;
    }
    return strcmp(left->id, right->id);
}

int rank_all(const Store *store, Expense *out, int cap) {
    int found = 0;
    int index = 0;
    while (index < store->count && found < cap) {
        out[found] = store->expenses[index];
        found += 1;
        index += 1;
    }
    qsort(out, (size_t)found, sizeof(Expense), compare_rank);
    return found;
}

int top_expenses(const Store *store, long long k, Expense *out, int cap) {
    if (k <= 0) {
        return 0;
    }
    int found = rank_all(store, out, cap);
    long long limit = k;
    if (limit > found) {
        limit = found;
    }
    return (int)limit;
}

int rank_category(const Store *store, const char *category, Expense *out, int cap) {
    int found = category_expenses(store, category, out, cap);
    qsort(out, (size_t)found, sizeof(Expense), compare_rank);
    return found;
}
