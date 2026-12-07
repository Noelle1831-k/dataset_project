#include "common.h"

int srch_expense_order(const void *left, const void *right) {
    const DomExpense *a = (const DomExpense *)left;
    const DomExpense *b = (const DomExpense *)right;
    if (a->amount_cents != b->amount_cents) {
        return a->amount_cents > b->amount_cents ? -1 : 1;
    }
    return strcmp(a->expense_id, b->expense_id);
}

int srch_category_order(const void *left, const void *right) {
    const CategoryRow *a = (const CategoryRow *)left;
    const CategoryRow *b = (const CategoryRow *)right;
    if (a->spend_cents != b->spend_cents) {
        return a->spend_cents > b->spend_cents ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

DomExpense *srch_filter(Registry *registry, const char *scope, int64_t minimum,
                        int64_t maximum, size_t *count_out) {
    *count_out = 0;
    if (registry->expense_count == 0) {
        return NULL;
    }
    DomExpense *items = (DomExpense *)malloc(registry->expense_count * sizeof(DomExpense));
    if (items == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < registry->expense_count; ++index) {
        DomExpense *expense = &registry->expenses[index];
        bool scope_match = strcmp(scope, "*") == 0 || strcmp(scope, expense->category) == 0;
        if (scope_match && expense->amount_cents >= minimum && expense->amount_cents <= maximum) {
            items[*count_out] = *expense;
            *count_out += 1;
        }
    }
    qsort(items, *count_out, sizeof(DomExpense), srch_expense_order);
    return items;
}

CategoryRow *srch_ranked(Registry *registry, int limit, size_t *count_out) {
    *count_out = 0;
    if (registry->expense_count == 0 || limit <= 0) {
        return NULL;
    }
    CategoryRow *rows = (CategoryRow *)calloc(registry->expense_count, sizeof(CategoryRow));
    if (rows == NULL) {
        return NULL;
    }
    size_t row_count = 0;
    for (size_t index = 0; index < registry->expense_count; ++index) {
        DomExpense *expense = &registry->expenses[index];
        size_t found = row_count;
        for (size_t scan = 0; scan < row_count; ++scan) {
            if (strcmp(rows[scan].name, expense->category) == 0) {
                found = scan;
                break;
            }
        }
        if (found == row_count) {
            snprintf(rows[found].name, DOM_TOKEN_CAP, "%s", expense->category);
            row_count += 1;
        }
        rows[found].spend_cents += expense->amount_cents;
        rows[found].count += 1;
    }
    qsort(rows, row_count, sizeof(CategoryRow), srch_category_order);
    *count_out = (size_t)limit < row_count ? (size_t)limit : row_count;
    return rows;
}

CategoryRow *srch_category_rows(Registry *registry, size_t *count_out) {
    CategoryName *names = reg_category_names(registry, count_out);
    if (names == NULL) {
        *count_out = 0;
        return NULL;
    }
    CategoryRow *rows = (CategoryRow *)calloc(*count_out, sizeof(CategoryRow));
    if (rows == NULL) {
        free(names);
        *count_out = 0;
        return NULL;
    }
    for (size_t index = 0; index < *count_out; ++index) {
        snprintf(rows[index].name, DOM_TOKEN_CAP, "%s", names[index].name);
        rows[index].spend_cents = reg_spend_for(registry, names[index].name);
        rows[index].budget_cents = reg_budget_for(registry, names[index].name);
        rows[index].over_budget = dom_over_budget(rows[index].spend_cents,
                                                  rows[index].budget_cents) ? 1 : 0;
        for (size_t scan = 0; scan < registry->expense_count; ++scan) {
            if (strcmp(registry->expenses[scan].category, names[index].name) == 0) {
                rows[index].count += 1;
            }
        }
    }
    free(names);
    return rows;
}
