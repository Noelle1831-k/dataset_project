#include "common.h"

static int cmp_int64(const void *left, const void *right) {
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

Summary met_calculate(const Registry *reg, int64_t budget) {
    Summary summary;
    int64_t *amounts;
    size_t index;
    memset(&summary, 0, sizeof(summary));
    summary.count = (int64_t)reg->count;
    summary.budget = budget;
    for (index = 0; index < reg->count; index++) {
        const Expense *item = &reg->items[index];
        summary.total += item->amount;
        if (item->essential == 1) {
            summary.essential += 1;
        } else {
            summary.optional += 1;
        }
    }
    summary.mean = summary.count > 0 ? summary.total / summary.count : 0;
    amounts = reg->count == 0 ? NULL : (int64_t *)malloc(reg->count * sizeof(int64_t));
    if (reg->count == 0) {
        summary.median = 0;
    } else if (amounts == NULL) {
        summary.median = 0;
    } else {
        for (index = 0; index < reg->count; index++) {
            amounts[index] = reg->items[index].amount;
        }
        qsort(amounts, reg->count, sizeof(int64_t), cmp_int64);
        if (summary.count % 2 == 1) {
            summary.median = amounts[reg->count / 2];
        } else {
            summary.median = (amounts[reg->count / 2 - 1] + amounts[reg->count / 2]) / 2;
        }
        free(amounts);
    }
    summary.over = budget > 0 && summary.total > budget ? 1 : 0;
    summary.status = dom_budget_status(summary.total, budget);
    return summary;
}

void met_print_record(FILE *out, const Expense *item) {
    fprintf(out, "RECORD %s %s %"PRId64" %d\n",
            item->id, item->category, item->amount, item->essential);
}

void met_print_filter(FILE *out, const Expense *rows, size_t count) {
    size_t index;
    fprintf(out, "COUNT %zu\n", count);
    for (index = 0; index < count; index++) {
        fprintf(out, "ITEM %s %s %"PRId64" %d\n",
                rows[index].id, rows[index].category,
                rows[index].amount, rows[index].essential);
    }
    fprintf(out, "END\n");
}

void met_print_leaderboard(FILE *out, const CategoryRow *rows, size_t count) {
    size_t index;
    fprintf(out, "COUNT %zu\n", count);
    for (index = 0; index < count; index++) {
        fprintf(out, "RANK %zu %s %"PRId64" %"PRId64"\n",
                index + 1, rows[index].category,
                rows[index].total, rows[index].records);
    }
    fprintf(out, "END\n");
}

void met_print_report(FILE *out, const Registry *reg, int64_t budget) {
    Summary summary = met_calculate(reg, budget);
    fprintf(out,
            "REPORT count=%"PRId64" total=%"PRId64" mean=%"PRId64
            " median=%"PRId64" essential=%"PRId64" optional=%"PRId64
            " over=%"PRId64" budget=%"PRId64" status=%s\n",
            summary.count, summary.total, summary.mean, summary.median,
            summary.essential, summary.optional, summary.over,
            summary.budget, summary.status);
}
