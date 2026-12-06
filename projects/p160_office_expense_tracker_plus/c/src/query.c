#include "app.h"

static int compare_day_id(const void *a, const void *b) {
    const Expense *left = (const Expense *)a;
    const Expense *right = (const Expense *)b;
    if (left->day != right->day) {
        return left->day - right->day;
    }
    return strcmp(left->id, right->id);
}

static int compare_id(const void *a, const void *b) {
    const Expense *left = (const Expense *)a;
    const Expense *right = (const Expense *)b;
    return strcmp(left->id, right->id);
}

int range_scan(const Store *store, int low, int high, Expense *out, int cap) {
    int found = 0;
    int index = 0;
    while (index < store->count && found < cap) {
        Expense expense = store->expenses[index];
        if (expense.day >= low && expense.day <= high) {
            out[found] = expense;
            found += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)found, sizeof(Expense), compare_day_id);
    return found;
}

long long count_in_range(const Store *store, int low, int high) {
    long long total = 0;
    int index = 0;
    while (index < store->count) {
        int day = store->expenses[index].day;
        if (day >= low && day <= high) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

int category_expenses(const Store *store, const char *category, Expense *out, int cap) {
    int found = store_category_items(store, category, out, cap);
    qsort(out, (size_t)found, sizeof(Expense), compare_id);
    return found;
}
