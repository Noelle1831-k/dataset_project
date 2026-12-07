#include "common.h"

static int srch_compare_expense(const void *left, const void *right) {
    const Expense *a = (const Expense *)left;
    const Expense *b = (const Expense *)right;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int srch_compare_rank(const void *left, const void *right) {
    const CategoryRank *a = (const CategoryRank *)left;
    const CategoryRank *b = (const CategoryRank *)right;
    if (a->spent != b->spent) {
        return a->spent > b->spent ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

int srch_category(const Registry *registry, const char *category, Expense *out, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->count && count < capacity; ++i) {
        if (strcmp(registry->items[i].category, category) == 0) {
            out[count] = registry->items[i];
            count += 1;
        }
    }
    qsort(out, (size_t)count, sizeof(Expense), srch_compare_expense);
    return count;
}

int srch_ranked(const Registry *registry, int64_t limit, Expense *out, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->count && count < capacity; ++i) {
        out[count] = registry->items[i];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Expense), srch_compare_expense);
    if (limit < (int64_t)count) {
        count = (int)limit;
    }
    return count;
}

int srch_category_ranks(const Registry *registry, CategoryRank *out, int capacity, int display) {
    CategoryName names[MAX_CATEGORIES];
    int name_count = reg_names(registry, names, MAX_CATEGORIES);
    int count = 0;
    for (int i = 0; i < name_count && count < capacity; ++i) {
        snprintf(out[count].name, sizeof(out[count].name), "%s", names[i].name);
        out[count].spent = reg_category_total(registry, names[i].name);
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(CategoryRank), srch_compare_rank);
    if (display < count) {
        count = display;
    }
    return count;
}

int64_t srch_total(const Expense *expenses, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += expenses[i].amount;
    }
    return total;
}
