#include "common.h"

typedef struct {
    size_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
} Stats;

static int compare_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

static Stats calculate_stats(const DomExpense *items, size_t count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = count;
    if (count == 0) {
        return stats;
    }
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        stats.count = 0;
        return stats;
    }
    for (size_t index = 0; index < count; ++index) {
        values[index] = items[index].amount_cents;
    }
    qsort(values, count, sizeof(int64_t), compare_value);
    for (size_t index = 0; index < count; ++index) {
        stats.total += values[index];
    }
    stats.mean = stats.total / (int64_t)count;
    stats.median = values[count / 2];
    size_t rank = (90 * count + 99) / 100;
    stats.p90 = values[rank - 1];
    free(values);
    return stats;
}

void met_print_filter(const DomExpense *items, size_t count) {
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) {
        total += items[index].amount_cents;
    }
    printf("FILTER count=%zu total_cents=%" PRId64 "\n", count, total);
    for (size_t index = 0; index < count; ++index) {
        printf("EXPENSE id=%s category=%s amount_cents=%" PRId64 "\n",
               items[index].expense_id, items[index].category, items[index].amount_cents);
    }
}

void met_print_stats(const char *scope, const DomExpense *items, size_t count, int64_t budget) {
    Stats stats = calculate_stats(items, count);
    int over = strcmp(scope, "*") != 0 && budget != UNSET_BUDGET &&
               stats.total > budget ? 1 : 0;
    printf("STATS category=%s count=%zu total_cents=%" PRId64 " mean_cents=%" PRId64
           " median_cents=%" PRId64 " p90_cents=%" PRId64 " over_budget=%d\n",
           scope, stats.count, stats.total, stats.mean, stats.median, stats.p90, over);
}

void met_print_top(const CategoryRow *rows, size_t count) {
    printf("TOP k=%zu\n", count);
    for (size_t index = 0; index < count; ++index) {
        printf("RANK %zu category=%s total_cents=%" PRId64 " count=%zu\n",
               index + 1, rows[index].name, rows[index].spend_cents, rows[index].count);
    }
}

void met_print_categories(const Registry *registry) {
    size_t count = 0;
    CategoryRow *rows = srch_category_rows((Registry *)registry, &count);
    printf("CATEGORIES count=%zu\n", count);
    for (size_t index = 0; index < count; ++index) {
        char budget[DOM_TOKEN_CAP];
        if (rows[index].budget_cents == UNSET_BUDGET) {
            snprintf(budget, sizeof(budget), "NONE");
        } else {
            snprintf(budget, sizeof(budget), "%" PRId64, rows[index].budget_cents);
        }
        printf("CATEGORY name=%s spend_cents=%" PRId64 " budget_cents=%s over_budget=%d\n",
               rows[index].name, rows[index].spend_cents, budget, rows[index].over_budget);
    }
    free(rows);
}
