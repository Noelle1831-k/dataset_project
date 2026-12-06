#include "app.h"

static int compare_amount(const void *a, const void *b) {
    long long left = *(const long long *)a;
    long long right = *(const long long *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

CategoryReport category_report(const Store *store, const char *category) {
    Expense items[MAX_EXPENSES];
    CategoryReport report;
    memset(&report, 0, sizeof(report));
    int found = category_expenses(store, category, items, MAX_EXPENSES);
    if (found == 0) {
        return report;
    }
    long long total = 0;
    long long high = items[0].amount;
    long long low = items[0].amount;
    int index = 0;
    while (index < found) {
        long long amount = items[index].amount;
        total += amount;
        if (amount > high) {
            high = amount;
        }
        if (amount < low) {
            low = amount;
        }
        index += 1;
    }
    report.count = found;
    report.total = total;
    report.mean = total / found;
    report.max_amount = high;
    report.min_amount = low;
    long long limit = 0;
    if (store_budget_of(store, category, &limit) && total > limit) {
        report.over = 1;
    }
    return report;
}

void format_report(const char *category, const CategoryReport *report, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT %s count=%lld total=%lld mean=%lld max=%lld min=%lld over=%d",
             category, report->count, report->total, report->mean,
             report->max_amount, report->min_amount, report->over);
}

void overall_stats(const Store *store, char *out, size_t cap) {
    if (store->count == 0) {
        snprintf(out, cap, "STATS count=0 total=0 mean=0 median=0 cats=0 topcat=- topcat_total=0");
        return;
    }
    long long total = 0;
    long long amounts[MAX_EXPENSES];
    char cats[MAX_EXPENSES][17];
    long long totals[MAX_EXPENSES];
    int cat_count = 0;
    int index = 0;
    while (index < store->count) {
        long long amount = store->expenses[index].amount;
        const char *cat = store->expenses[index].cat;
        total += amount;
        amounts[index] = amount;
        int slot = 0;
        int found = 0;
        while (slot < cat_count) {
            if (strcmp(cats[slot], cat) == 0) {
                found = 1;
                break;
            }
            slot += 1;
        }
        if (found) {
            totals[slot] += amount;
        } else {
            snprintf(cats[cat_count], sizeof(cats[cat_count]), "%s", cat);
            totals[cat_count] = amount;
            cat_count += 1;
        }
        index += 1;
    }
    qsort(amounts, (size_t)store->count, sizeof(long long), compare_amount);
    long long median = amounts[(store->count - 1) / 2];
    long long mean = total / store->count;
    const char *best_cat = "-";
    long long best_total = -1;
    int pos = 0;
    while (pos < cat_count) {
        if (totals[pos] > best_total ||
            (totals[pos] == best_total && strcmp(cats[pos], best_cat) < 0)) {
            best_total = totals[pos];
            best_cat = cats[pos];
        }
        pos += 1;
    }
    snprintf(out, cap,
             "STATS count=%d total=%lld mean=%lld median=%lld cats=%d topcat=%s topcat_total=%lld",
             store->count, total, mean, median, cat_count, best_cat, best_total);
}
