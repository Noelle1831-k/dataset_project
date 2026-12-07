#include "common.h"

static int met_compare_values(const void *left, const void *right) {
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

int64_t met_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_nearest_rank(const int64_t *values, size_t count, int64_t tenths) {
    if (count == 0) {
        return 0;
    }
    int64_t rank = (tenths * (int64_t)count + 9) / 10;
    return values[(size_t)(rank - 1)];
}

typedef struct {
    char name[25];
    int64_t total;
    int64_t count;
} CategoryTotal;

static CategoryTotal *met_category(CategoryTotal *totals, size_t *count,
                                   const char *name) {
    for (size_t index = 0; index < *count; ++index) {
        if (strcmp(totals[index].name, name) == 0) {
            return &totals[index];
        }
    }
    CategoryTotal *slot = &totals[*count];
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->total = 0;
    slot->count = 0;
    *count += 1;
    return slot;
}

static int met_compare_names(const void *left, const void *right) {
    const CategoryTotal *a = (const CategoryTotal *)left;
    const CategoryTotal *b = (const CategoryTotal *)right;
    return strcmp(a->name, b->name);
}

int met_report(const Registry *registry, const char *period, Output *output) {
    Expense *rows = NULL;
    size_t count = 0;
    if (reg_period_rows(registry, period, &rows, &count) != 0) {
        out_add(output, "ERR MEMORY");
        return -1;
    }
    int64_t *values = NULL;
    if (count > 0) {
        values = malloc(count * sizeof(int64_t));
        if (values == NULL) {
            free(rows);
            out_add(output, "ERR MEMORY");
            return -1;
        }
    }
    int64_t total = 0;
    int64_t essential = 0;
    for (size_t index = 0; index < count; ++index) {
        values[index] = rows[index].amount;
        total += rows[index].amount;
        if (rows[index].essential == 1) {
            essential += rows[index].amount;
        }
    }
    if (count > 1) {
        qsort(values, count, sizeof(int64_t), met_compare_values);
    }
    int64_t limit = 0;
    bool has_limit = reg_budget_for(registry, period, &limit);
    int64_t utilization = 0;
    bool has_utilization = dom_utilization_bps(total, has_limit, limit, &utilization);
    int64_t variance = has_limit ? limit - total : 0;
    int64_t overage = has_limit && total > limit ? total - limit : 0;
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "REPORT %s", period);
    out_add(output, line);
    snprintf(line, sizeof(line), "TOTAL %" PRId64, total);
    out_add(output, line);
    snprintf(line, sizeof(line), "COUNT %zu", count);
    out_add(output, line);
    snprintf(line, sizeof(line), "ESSENTIAL %" PRId64, essential);
    out_add(output, line);
    if (has_limit) {
        snprintf(line, sizeof(line), "BUDGET %" PRId64, limit);
    } else {
        snprintf(line, sizeof(line), "BUDGET NONE");
    }
    out_add(output, line);
    if (has_utilization) {
        snprintf(line, sizeof(line), "UTIL_BPS %" PRId64, utilization);
    } else {
        snprintf(line, sizeof(line), "UTIL_BPS NONE");
    }
    out_add(output, line);
    if (has_limit) {
        snprintf(line, sizeof(line), "VARIANCE %" PRId64, variance);
    } else {
        snprintf(line, sizeof(line), "VARIANCE NONE");
    }
    out_add(output, line);
    snprintf(line, sizeof(line), "STATUS %s",
             dom_budget_status(total, has_limit, limit));
    out_add(output, line);
    snprintf(line, sizeof(line), "MEDIAN %" PRId64, met_median(values, count));
    out_add(output, line);
    snprintf(line, sizeof(line), "P90 %" PRId64, met_nearest_rank(values, count, 9));
    out_add(output, line);
    snprintf(line, sizeof(line), "OVERAGE %" PRId64, overage);
    out_add(output, line);
    CategoryTotal *totals = NULL;
    size_t category_count = 0;
    if (count > 0) {
        totals = calloc(count, sizeof(CategoryTotal));
        if (totals == NULL) {
            free(rows);
            free(values);
            out_add(output, "ERR MEMORY");
            return -1;
        }
        for (size_t index = 0; index < count; ++index) {
            CategoryTotal *slot = met_category(totals, &category_count,
                                               rows[index].category);
            slot->total += rows[index].amount;
            slot->count += 1;
        }
        if (category_count > 1) {
            qsort(totals, category_count, sizeof(CategoryTotal), met_compare_names);
        }
    }
    if (category_count == 0) {
        out_add(output, "TOP NONE");
    } else {
        size_t top = 0;
        for (size_t index = 1; index < category_count; ++index) {
            if (totals[index].total > totals[top].total) {
                top = index;
            }
        }
        snprintf(line, sizeof(line), "TOP %s %" PRId64,
                 totals[top].name, totals[top].total);
        out_add(output, line);
    }
    for (size_t index = 0; index < category_count; ++index) {
        snprintf(line, sizeof(line), "CAT %s %" PRId64 " %" PRId64,
                 totals[index].name, totals[index].total, totals[index].count);
        out_add(output, line);
    }
    free(totals);
    free(values);
    free(rows);
    return 0;
}
