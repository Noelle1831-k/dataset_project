#include "common.h"

static int cmp_expense(const void *left, const void *right) {
    const Expense *a = (const Expense *)left;
    const Expense *b = (const Expense *)right;
    int name_order;
    if (a->amount < b->amount) {
        return -1;
    }
    if (a->amount > b->amount) {
        return 1;
    }
    name_order = strcmp(a->id, b->id);
    return name_order;
}

Expense *srch_filter(const Registry *reg, const char *category,
                     int64_t low, int64_t high, size_t *count) {
    Expense *rows;
    size_t index;
    size_t used = 0;
    *count = 0;
    if (reg->count == 0) {
        return NULL;
    }
    rows = (Expense *)malloc(reg->count * sizeof(Expense));
    if (rows == NULL) {
        return NULL;
    }
    for (index = 0; index < reg->count; index++) {
        const Expense *item = &reg->items[index];
        if (strcmp(category, "*") != 0 && strcmp(category, item->category) != 0) {
            continue;
        }
        if (item->amount < low || item->amount > high) {
            continue;
        }
        rows[used++] = *item;
    }
    qsort(rows, used, sizeof(Expense), cmp_expense);
    *count = used;
    return rows;
}

static int cmp_category(const void *left, const void *right) {
    const CategoryRow *a = (const CategoryRow *)left;
    const CategoryRow *b = (const CategoryRow *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    return strcmp(a->category, b->category);
}

static CategoryRow *rank_find(CategoryRow *rows, size_t count, const char *category) {
    size_t index;
    for (index = 0; index < count; index++) {
        if (strcmp(rows[index].category, category) == 0) {
            return &rows[index];
        }
    }
    return NULL;
}

CategoryRow *srch_rank(const Registry *reg, int limit, size_t *count) {
    CategoryRow *rows;
    size_t used = 0;
    size_t index;
    *count = 0;
    if (reg->count == 0) {
        return NULL;
    }
    rows = (CategoryRow *)malloc(reg->count * sizeof(CategoryRow));
    if (rows == NULL) {
        return NULL;
    }
    for (index = 0; index < reg->count; index++) {
        const Expense *item = &reg->items[index];
        CategoryRow *cell = rank_find(rows, used, item->category);
        if (cell == NULL) {
            cell = &rows[used++];
            snprintf(cell->category, sizeof(cell->category), "%s", item->category);
            cell->total = 0;
            cell->records = 0;
        }
        cell->total += item->amount;
        cell->records += 1;
    }
    qsort(rows, used, sizeof(CategoryRow), cmp_category);
    if ((int)used > limit) {
        used = (size_t)limit;
    }
    *count = used;
    return rows;
}
