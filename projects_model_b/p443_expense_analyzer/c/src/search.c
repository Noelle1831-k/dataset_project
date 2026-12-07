#include "common.h"

static int compare_ranked(const void *left, const void *right)
{
    const Expense *a = (const Expense *)left;
    const Expense *b = (const Expense *)right;
    if (a->amount > b->amount) {
        return -1;
    }
    if (a->amount < b->amount) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int srch_build_rows(const Registry *registry, const char *category,
                    CategoryRow *rows, int maximum)
{
    char names[MAX_CATEGORIES][MAX_CAT + 1];
    int name_count;
    int i;
    if (category != NULL) {
        strcpy(names[0], category);
        name_count = 1;
    } else {
        name_count = reg_collect_categories(registry, names, MAX_CATEGORIES);
    }
    if (name_count > maximum) {
        name_count = maximum;
    }
    for (i = 0; i < name_count; i++) {
        dom_project_row(names[i], reg_spend_for(registry, names[i]),
                        reg_budget_limit(registry, names[i]), &rows[i]);
    }
    return name_count;
}

int srch_collect_leaderboard(const Registry *registry, int width,
                             const char *category, Expense *selected, int maximum)
{
    int count = 0;
    int limit;
    int i;
    for (i = 0; i < MAX_EXPENSES; i++) {
        const Expense *expense = &registry->expenses[i];
        if (!expense->used) {
            continue;
        }
        if (category != NULL && strcmp(expense->category, category) != 0) {
            continue;
        }
        if (count < maximum) {
            selected[count++] = *expense;
        }
    }
    qsort(selected, (size_t)count, sizeof(Expense), compare_ranked);
    limit = width;
    if (width > maximum) {
        limit = maximum;
    }
    return count < limit ? count : limit;
}

int srch_derive_amounts(const Registry *registry, const char *category,
                        int64_t *values, int maximum)
{
    int count = 0;
    int i;
    for (i = 0; i < MAX_EXPENSES; i++) {
        const Expense *expense = &registry->expenses[i];
        if (!expense->used) {
            continue;
        }
        if (category != NULL && strcmp(expense->category, category) != 0) {
            continue;
        }
        if (count < maximum) {
            values[count++] = expense->amount;
        }
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    return count;
}
