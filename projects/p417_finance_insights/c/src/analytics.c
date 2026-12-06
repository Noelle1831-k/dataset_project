#include "app.h"

static int compare_amounts(const void *left, const void *right) {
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

long long compute_median(long long *values, int count) {
    int middle;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_amounts);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Summary summarize(const LedgerStore *store) {
    Summary summary;
    long long expenses[MAX_ITEMS];
    int expense_count = 0;
    int index;
    summary.income = 0;
    summary.expense = 0;
    summary.net = 0;
    summary.count = 0;
    summary.avg_expense = 0;
    summary.median_expense = 0;
    for (index = 0; index < store->count; index += 1) {
        const Tx *item = &store->items[index];
        summary.count += 1;
        if (item->type == 'I') {
            summary.income += item->amount;
        } else {
            summary.expense += item->amount;
            expenses[expense_count] = item->amount;
            expense_count += 1;
        }
    }
    summary.net = summary.income - summary.expense;
    if (expense_count > 0) {
        summary.avg_expense = summary.expense / expense_count;
    }
    summary.median_expense = compute_median(expenses, expense_count);
    return summary;
}

void format_summary(const Summary *summary, char *out, size_t capacity) {
    snprintf(out, capacity,
             "STATS income=%lld expense=%lld net=%lld count=%d "
             "avg_expense=%lld median_expense=%lld",
             summary->income, summary->expense, summary->net, summary->count,
             summary->avg_expense, summary->median_expense);
}
